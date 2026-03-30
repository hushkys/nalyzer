#include "packet_sniffer.h"
#include <winsock2.h>
#include <ws2tcpip.h>
#include <iphlpapi.h>
#include <mstcpip.h>
#include <iostream>
#include <mutex>
#include <thread>
#include <chrono>
#include <vector>
#include <cstring>

std::atomic<bool> PacketSniffer::m_running(false);
std::vector<PacketInfo> PacketSniffer::m_packets;
std::mutex g_pktMtx;

namespace {

std::once_flag g_sniffWsa;
void ensureWinsock() {
    std::call_once(g_sniffWsa, []() {
        WSADATA wsa;
        WSAStartup(MAKEWORD(2, 2), &wsa);
    });
}

void pickBindAddrFn(u_long& outAddr) {
    ULONG bufLen = 15000;
    std::vector<BYTE> buf(bufLen);
    ULONG flags = GAA_FLAG_INCLUDE_PREFIX;
    if (GetAdaptersAddresses(AF_INET, flags, nullptr, (PIP_ADAPTER_ADDRESSES)buf.data(), &bufLen) != ERROR_SUCCESS) {
        buf.resize(bufLen);
        if (GetAdaptersAddresses(AF_INET, flags, nullptr, (PIP_ADAPTER_ADDRESSES)buf.data(), &bufLen) != ERROR_SUCCESS) {
            outAddr = htonl(INADDR_ANY);
            return;
        }
    }
    for (PIP_ADAPTER_ADDRESSES a = (PIP_ADAPTER_ADDRESSES)buf.data(); a; a = a->Next) {
        if (a->OperStatus != IfOperStatusUp) continue;
        if (a->IfType == IF_TYPE_SOFTWARE_LOOPBACK) continue;
        for (PIP_ADAPTER_UNICAST_ADDRESS u = a->FirstUnicastAddress; u; u = u->Next) {
            if (u->Address.lpSockaddr->sa_family != AF_INET) continue;
            auto* sin = (sockaddr_in*)u->Address.lpSockaddr;
            if (sin->sin_addr.s_addr == htonl(INADDR_LOOPBACK)) continue;
            outAddr = sin->sin_addr.s_addr;
            return;
        }
    }
    outAddr = htonl(INADDR_ANY);
}

void parseIpv4Packet(const char* buffer, int size, PacketInfo& p) {
    const auto* b = reinterpret_cast<const unsigned char*>(buffer);
    if (size < 20) {
        p.protocol = "RAW";
        p.length = size;
        p.sourceIp = "?";
        p.destIp = "?";
        return;
    }
    int ihl = (b[0] & 0x0f) * 4;
    if (ihl < 20 || size < ihl) {
        p.protocol = "RAW";
        p.length = size;
        p.sourceIp = "?";
        p.destIp = "?";
        return;
    }
    uint8_t proto = b[9];
    in_addr sa{}, da{};
    std::memcpy(&sa, b + 12, 4);
    std::memcpy(&da, b + 16, 4);
    char sbuf[INET_ADDRSTRLEN], dbuf[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &sa, sbuf, sizeof(sbuf));
    inet_ntop(AF_INET, &da, dbuf, sizeof(dbuf));
    p.sourceIp = sbuf;
    p.destIp = dbuf;
    p.length = size;

    if (proto == IPPROTO_TCP) p.protocol = "TCP";
    else if (proto == IPPROTO_UDP) p.protocol = "UDP";
    else if (proto == IPPROTO_ICMP) p.protocol = "ICMP";
    else p.protocol = "IP/" + std::to_string((int)proto);
}

} // namespace

void PacketSniffer::start() {
    if (m_running) return;
    m_running = true;
    std::thread(snifferThread).detach();
}

void PacketSniffer::stop() {
    m_running = false;
}

std::vector<PacketInfo> PacketSniffer::getLatestPackets() {
    std::lock_guard<std::mutex> lock(g_pktMtx);
    auto p = m_packets;
    m_packets.clear();
    return p;
}

void PacketSniffer::snifferThread() {
    ensureWinsock();
    SOCKET sniffer = socket(AF_INET, SOCK_RAW, IPPROTO_IP);
    if (sniffer == INVALID_SOCKET) {
        std::cerr << "[Sniffer] SOCK_RAW not available (need Administrator + free port bind)." << std::endl;
        return;
    }

    u_long bindAddr = htonl(INADDR_ANY);
    pickBindAddrFn(bindAddr);
    tryBind:
    sockaddr_in local{};
    local.sin_family = AF_INET;
    local.sin_port = 0;
    local.sin_addr.s_addr = bindAddr;

    if (bind(sniffer, (sockaddr*)&local, sizeof(local)) == SOCKET_ERROR) {
        if (bindAddr != htonl(INADDR_ANY)) {
            bindAddr = htonl(INADDR_ANY);
            goto tryBind;
        }
        closesocket(sniffer);
        std::cerr << "[Sniffer] bind() failed." << std::endl;
        return;
    }

    DWORD flag = RCVALL_ON;
    DWORD out = 0;
    if (WSAIoctl(sniffer, SIO_RCVALL, &flag, sizeof(flag), nullptr, 0, &out, nullptr, nullptr) == SOCKET_ERROR) {
        // Continue without promiscuous — still see host traffic on some setups
    }

    char buffer[65536];
    while (m_running) {
        int sz = recvfrom(sniffer, buffer, sizeof(buffer), 0, nullptr, nullptr);
        if (sz > 0) {
            PacketInfo pkt;
            parseIpv4Packet(buffer, sz, pkt);
            std::lock_guard<std::mutex> lock(g_pktMtx);
            m_packets.push_back(pkt);
            if (m_packets.size() > 100) m_packets.erase(m_packets.begin());
        } else {
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }
    }
    closesocket(sniffer);
}
