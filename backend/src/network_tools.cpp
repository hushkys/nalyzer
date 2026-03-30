#include "network_tools.h"
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windns.h>
#include <iphlpapi.h>
#include <thread>
#include <mutex>
#include <future>
#include <iostream>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <array>
#include <stdio.h>

namespace {

std::once_flag g_wsaOnce;
void ensureWinsock() {
    std::call_once(g_wsaOnce, []() {
        WSADATA wsa;
        WSAStartup(MAKEWORD(2, 2), &wsa);
    });
}

static void trim(std::string& s) {
    while (!s.empty() && (s.back() == ' ' || s.back() == '\r' || s.back() == '\n' || s.back() == '\t')) s.pop_back();
    size_t i = 0;
    while (i < s.size() && (s[i] == ' ' || s[i] == '\t')) i++;
    if (i) s.erase(0, i);
}

static bool resolveHostIpv4(const std::string& host, std::string& outIp) {
    ensureWinsock();
    sockaddr_in addr{};
    if (inet_pton(AF_INET, host.c_str(), &addr.sin_addr) == 1) {
        outIp = host;
        return true;
    }
    addrinfo hints{};
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    addrinfo* res = nullptr;
    if (getaddrinfo(host.c_str(), nullptr, &hints, &res) != 0 || !res) return false;
    char buf[INET_ADDRSTRLEN];
    void* src = &((sockaddr_in*)res->ai_addr)->sin_addr;
    inet_ntop(AF_INET, src, buf, sizeof(buf));
    outIp = buf;
    freeaddrinfo(res);
    return true;
}

static void appendDnsQuery(const char* host, WORD type, std::vector<DnsResult>& out) {
    PDNS_RECORD pRecord = nullptr;
    DNS_STATUS st = DnsQuery_A(host, type, DNS_QUERY_BYPASS_CACHE, nullptr, &pRecord, nullptr);
    if (st != 0 || !pRecord) return;

    for (PDNS_RECORD r = pRecord; r; r = r->pNext) {
        switch (r->wType) {
        case DNS_TYPE_MX: {
            std::string ex = r->Data.MX.pNameExchange ? r->Data.MX.pNameExchange : "";
            out.push_back({"MX", std::to_string(r->Data.MX.wPreference) + " " + ex});
            break;
        }
        case DNS_TYPE_NS:
            if (r->Data.NS.pNameHost)
                out.push_back({"NS", std::string(r->Data.NS.pNameHost)});
            break;
        case DNS_TYPE_CNAME:
            if (r->Data.CNAME.pNameHost)
                out.push_back({"CNAME", std::string(r->Data.CNAME.pNameHost)});
            break;
        case DNS_TYPE_TEXT: {
            auto& td = r->Data.TXT;
            if (td.dwStringCount > 0 && td.pStringArray[0])
                out.push_back({"TXT", std::string(td.pStringArray[0])});
            break;
        }
        default:
            break;
        }
    }
    DnsRecordListFree(pRecord, DnsFreeRecordList);
}

static std::string whoisQueryServer(const std::string& serverHost, const std::string& query) {
    ensureWinsock();
    std::string result;
    SOCKET s = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (s == INVALID_SOCKET) return "Socket creation failed.";

    DWORD timeout = 5000;
    setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, (char*)&timeout, sizeof(timeout));
    setsockopt(s, SOL_SOCKET, SO_SNDTIMEO, (char*)&timeout, sizeof(timeout));

    std::string ip;
    if (!resolveHostIpv4(serverHost, ip)) {
        closesocket(s);
        return "DNS resolution failed for WHOIS server: " + serverHost;
    }

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(43);
    inet_pton(AF_INET, ip.c_str(), &addr.sin_addr);

    if (connect(s, (sockaddr*)&addr, sizeof(addr)) != 0) {
        closesocket(s);
        return "Connection to WHOIS server failed: " + serverHost;
    }

    std::string q = query + "\r\n";
    send(s, q.c_str(), (int)q.length(), 0);

    char buffer[4096];
    int n;
    while ((n = recv(s, buffer, sizeof(buffer) - 1, 0)) > 0) {
        buffer[n] = '\0';
        result += buffer;
    }
    closesocket(s);
    return result;
}

static std::string extractWhoisReferral(const std::string& body) {
    std::istringstream iss(body);
    std::string line;
    while (std::getline(iss, line)) {
        std::string lower = line;
        std::transform(lower.begin(), lower.end(), lower.begin(), [](unsigned char c) { return (char)std::tolower(c); });
        size_t pos = lower.find("whois server:");
        if (pos == std::string::npos) pos = lower.find("registrar whois server:");
        if (pos == std::string::npos) continue;
        size_t colon = line.find(':');
        if (colon == std::string::npos) continue;
        std::string server = line.substr(colon + 1);
        trim(server);
        if (server.size() > 3 && server.find('.') != std::string::npos)
            return server;
    }
    return "";
}

static bool isSafeTracerouteHost(const std::string& h) {
    if (h.empty() || h.size() > 253) return false;
    for (char c : h) {
        if (!(std::isalnum((unsigned char)c) || c == '.' || c == '-')) return false;
    }
    return true;
}

} // namespace

std::vector<PortResult> NetworkTools::scanPorts(const std::string& host, int startPort, int endPort) {
    ensureWinsock();
    std::vector<PortResult> results;
    std::mutex mtx;
    std::vector<std::future<void>> futures;

    std::string targetIp;
    if (!resolveHostIpv4(host, targetIp)) {
        return results;
    }

    auto scanPort = [&](int port) {
        SOCKET sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
        if (sock == INVALID_SOCKET) return;

        DWORD timeout = 500;
        setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, (char*)&timeout, sizeof(timeout));

        sockaddr_in addr{};
        addr.sin_family = AF_INET;
        addr.sin_port = htons((u_short)port);
        inet_pton(AF_INET, targetIp.c_str(), &addr.sin_addr);

        bool isOpen = (connect(sock, (sockaddr*)&addr, sizeof(addr)) == 0);
        closesocket(sock);

        if (isOpen) {
            std::lock_guard<std::mutex> lock(mtx);
            results.push_back({port, true, "Unknown"});
        }
    };

    for (int p = startPort; p <= endPort; p++) {
        futures.push_back(std::async(std::launch::async, scanPort, p));
        if (futures.size() > 50) {
            for (auto& f : futures) f.wait();
            futures.clear();
        }
    }

    for (auto& f : futures) f.wait();
    return results;
}

std::vector<DnsResult> NetworkTools::resolveDns(const std::string& host) {
    ensureWinsock();
    std::vector<DnsResult> results;

    addrinfo hints{};
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    addrinfo* res = nullptr;
    if (getaddrinfo(host.c_str(), nullptr, &hints, &res) == 0 && res) {
        for (addrinfo* p = res; p != nullptr; p = p->ai_next) {
            char ipStr[INET6_ADDRSTRLEN];
            void* addrPtr;
            std::string type;
            if (p->ai_family == AF_INET) {
                addrPtr = &((sockaddr_in*)p->ai_addr)->sin_addr;
                type = "A";
            } else if (p->ai_family == AF_INET6) {
                addrPtr = &((sockaddr_in6*)p->ai_addr)->sin6_addr;
                type = "AAAA";
            } else continue;
            inet_ntop(p->ai_family, addrPtr, ipStr, sizeof(ipStr));
            results.push_back({type, ipStr});
        }
        freeaddrinfo(res);
    }

    const char* h = host.c_str();
    appendDnsQuery(h, DNS_TYPE_MX, results);
    appendDnsQuery(h, DNS_TYPE_NS, results);
    appendDnsQuery(h, DNS_TYPE_TEXT, results);
    appendDnsQuery(h, DNS_TYPE_CNAME, results);

    return results;
}

std::string NetworkTools::whois(const std::string& host) {
    ensureWinsock();
    std::string query = host;
    trim(query);
    if (query.empty()) return "Empty query.";

    std::string first = whoisQueryServer("whois.iana.org", query);
    if (first.empty()) return "No response from whois.iana.org";

    std::string ref = extractWhoisReferral(first);
    if (!ref.empty() && ref != "whois.iana.org") {
        std::string second = whoisQueryServer(ref, query);
        if (!second.empty())
            return "=== Referral: " + ref + " ===\r\n\r\n" + second;
    }
    return first;
}

std::vector<Connection> NetworkTools::getActiveConnections() {
    std::vector<Connection> connections;
    DWORD size = 0;
    GetExtendedTcpTable(NULL, &size, FALSE, AF_INET, TCP_TABLE_OWNER_PID_ALL, 0);
    if (size == 0) return connections;

    std::vector<BYTE> buffer(size);
    if (GetExtendedTcpTable(buffer.data(), &size, FALSE, AF_INET, TCP_TABLE_OWNER_PID_ALL, 0) == NO_ERROR) {
        auto* table = (MIB_TCPTABLE_OWNER_PID*)buffer.data();
        for (DWORD i = 0; i < table->dwNumEntries && i < 80; i++) {
            MIB_TCPROW_OWNER_PID row = table->table[i];
            if (row.dwState == MIB_TCP_STATE_ESTAB) {
                char srcIp[INET_ADDRSTRLEN];
                char destIp[INET_ADDRSTRLEN];
                inet_ntop(AF_INET, &row.dwLocalAddr, srcIp, INET_ADDRSTRLEN);
                inet_ntop(AF_INET, &row.dwRemoteAddr, destIp, INET_ADDRSTRLEN);

                Connection c;
                c.src = std::string(srcIp) + ":" + std::to_string(ntohs((u_short)row.dwLocalPort));
                c.dest = std::string(destIp) + ":" + std::to_string(ntohs((u_short)row.dwRemotePort));
                c.protocol = "TCP";
                c.length = 0;
                connections.push_back(c);
            }
        }
    }
    return connections;
}

std::vector<std::string> NetworkTools::traceroute(const std::string& host) {
    std::vector<std::string> lines;
    if (!isSafeTracerouteHost(host)) {
        lines.push_back("Invalid hostname (allowed: letters, digits, dot, hyphen).");
        return lines;
    }

    std::string cmd = "cmd /c tracert -d -h 30 " + host;
    FILE* pipe = _popen(cmd.c_str(), "r");
    if (!pipe) {
        lines.push_back("Failed to run tracert.");
        return lines;
    }
    std::array<char, 512> buf{};
    while (fgets(buf.data(), (int)buf.size(), pipe)) {
        std::string line(buf.data());
        trim(line);
        if (!line.empty()) lines.push_back(line);
    }
    _pclose(pipe);
    if (lines.empty()) lines.push_back("(no output from tracert — try running backend as Administrator)");
    return lines;
}
