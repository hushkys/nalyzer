#include "dns_server.h"
#include "domain_blocker.h"
#include <winsock2.h>
#include <ws2tcpip.h>
#include <thread>
#include <atomic>
#include <iostream>
#include <vector>

static std::atomic<bool> g_dnsRunning(false);
static SOCKET g_dnsSocket = INVALID_SOCKET;

static std::string extractDomain(const char* buffer, int len, int& offset) {
    std::string domain = "";
    while (offset < len) {
        int labelLen = (unsigned char)buffer[offset++];
        if (labelLen == 0) break;
        if ((labelLen & 0xC0) == 0xC0) { // Pointer
            offset++;
            break; 
        }
        if (!domain.empty()) domain += ".";
        if (offset + labelLen <= len) {
            domain.append(buffer + offset, labelLen);
            offset += labelLen;
        } else {
            break;
        }
    }
    return domain;
}

static bool isDomainBlocked(const std::string& queryDomain) {
    auto blocked = DomainBlocker::getBlockedDomains();
    std::string lowerQuery = queryDomain;
    for (auto& c : lowerQuery) c = tolower(c);

    for (const auto& b : blocked) {
        std::string lowerB = b;
        for (auto& c : lowerB) c = tolower(c);
        
        if (lowerQuery == lowerB || lowerQuery.find("." + lowerB) != std::string::npos) {
            return true;
        }
    }
    return false;
}

void DnsServer::start() {
    if (g_dnsRunning) return;
    g_dnsRunning = true;

    std::thread([]() {
        WSADATA wsa;
        WSAStartup(MAKEWORD(2, 2), &wsa);

        g_dnsSocket = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
        if (g_dnsSocket == INVALID_SOCKET) { g_dnsRunning = false; return; }

        sockaddr_in serverAddr = {};
        serverAddr.sin_family = AF_INET;
        serverAddr.sin_port = htons(53);
        serverAddr.sin_addr.s_addr = INADDR_ANY;

        if (bind(g_dnsSocket, (sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
            std::cerr << "Failed to bind DNS port 53. Port might be in use." << std::endl;
            closesocket(g_dnsSocket);
            g_dnsRunning = false;
            return;
        }

        char buffer[2048];
        sockaddr_in clientAddr;
        int clientLen = sizeof(clientAddr);

        // Forwarder socket
        SOCKET fwdSocket = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
        sockaddr_in fwdAddr = {};
        fwdAddr.sin_family = AF_INET;
        fwdAddr.sin_port = htons(53);
        inet_pton(AF_INET, "8.8.8.8", &fwdAddr.sin_addr);

        // Make recvfrom timeout so we can exit cleanly
        DWORD timeout = 1000;
        setsockopt(g_dnsSocket, SOL_SOCKET, SO_RCVTIMEO, (const char*)&timeout, sizeof(timeout));
        setsockopt(fwdSocket, SOL_SOCKET, SO_RCVTIMEO, (const char*)&timeout, sizeof(timeout));

        while (g_dnsRunning) {
            int bytes = recvfrom(g_dnsSocket, buffer, sizeof(buffer), 0, (sockaddr*)&clientAddr, &clientLen);
            if (bytes <= 12) continue; // Minimum DNS header

            int offset = 12;
            std::string qDomain = extractDomain(buffer, bytes, offset);

            if (isDomainBlocked(qDomain)) {
                // Craft block response (0.0.0.0)
                char resp[512];
                if (bytes > 256) bytes = 256;
                memcpy(resp, buffer, bytes);
                
                resp[2] |= 0x80; // QR = 1 (Response)
                resp[3] |= 0x80; // RA = 1 (Recursion Available)
                
                // ANCOUNT = 1
                resp[6] = 0; resp[7] = 1;
                // NSCOUNT = 0, ARCOUNT = 0
                resp[8] = 0; resp[9] = 0; resp[10] = 0; resp[11] = 0;

                int ptr = bytes;
                
                // Name pointer to question
                resp[ptr++] = 0xC0;
                resp[ptr++] = 0x0C;
                
                // Type A (1)
                resp[ptr++] = 0x00; resp[ptr++] = 0x01;
                // Class IN (1)
                resp[ptr++] = 0x00; resp[ptr++] = 0x01;
                // TTL (60s)
                resp[ptr++] = 0x00; resp[ptr++] = 0x00; resp[ptr++] = 0x00; resp[ptr++] = 0x3C;
                // RDLENGTH (4)
                resp[ptr++] = 0x00; resp[ptr++] = 0x04;
                // RDATA (0.0.0.0)
                resp[ptr++] = 0; resp[ptr++] = 0; resp[ptr++] = 0; resp[ptr++] = 0;

                sendto(g_dnsSocket, resp, ptr, 0, (sockaddr*)&clientAddr, clientLen);
                std::cout << "Blocked DNS: " << qDomain << std::endl;
            } else {
                // Forward to 8.8.8.8
                sendto(fwdSocket, buffer, bytes, 0, (sockaddr*)&fwdAddr, sizeof(fwdAddr));
                
                char fwdResp[2048];
                sockaddr_in fwdRespAddr;
                int fwdRespLen = sizeof(fwdRespAddr);
                int fwdBytes = recvfrom(fwdSocket, fwdResp, sizeof(fwdResp), 0, (sockaddr*)&fwdRespAddr, &fwdRespLen);
                
                if (fwdBytes > 0) {
                    sendto(g_dnsSocket, fwdResp, fwdBytes, 0, (sockaddr*)&clientAddr, clientLen);
                }
            }
        }
        closesocket(fwdSocket);
        closesocket(g_dnsSocket);
        WSACleanup();
    }).detach();
}

void DnsServer::stop() {
    g_dnsRunning = false;
}
