#include "vpn_monitor.h"
#include <winsock2.h>
#include <iphlpapi.h>
#include <ws2tcpip.h>
#include <iostream>

VpnStatus VpnMonitor::checkVpn() {
    VpnStatus status = { false, "", "" };
    
    ULONG family = AF_UNSPEC;
    ULONG flags = GAA_FLAG_INCLUDE_PREFIX;
    ULONG outBufLen = 15000;
    PIP_ADAPTER_ADDRESSES pAddresses = (IP_ADAPTER_ADDRESSES*)malloc(outBufLen);
    
    if (GetAdaptersAddresses(family, flags, NULL, pAddresses, &outBufLen) == NO_ERROR) {
        PIP_ADAPTER_ADDRESSES pCurrAddresses = pAddresses;
        while (pCurrAddresses) {
            if (pCurrAddresses->OperStatus == IfOperStatusUp) {
                // Check if it's PPP, Tunnel, or description contains known VPN keywords
                std::wstring desc(pCurrAddresses->Description);
                std::string descA(desc.begin(), desc.end());
                
                // Convert to lowercase for easier string matching
                for (auto& c : descA) c = tolower(c);
                
                if (pCurrAddresses->IfType == IF_TYPE_PPP || 
                    pCurrAddresses->IfType == IF_TYPE_TUNNEL ||
                    descA.find("tap") != std::string::npos ||
                    descA.find("tun") != std::string::npos ||
                    descA.find("wireguard") != std::string::npos ||
                    descA.find("vpn") != std::string::npos) {
                    
                    status.isActive = true;
                    
                    if (pCurrAddresses->FirstUnicastAddress) {
                        char ipStr[INET6_ADDRSTRLEN] = {0};
                        SOCKADDR* sockaddr = pCurrAddresses->FirstUnicastAddress->Address.lpSockaddr;
                        if (sockaddr->sa_family == AF_INET) {
                            inet_ntop(AF_INET, &((sockaddr_in*)sockaddr)->sin_addr, ipStr, sizeof(ipStr));
                        } else if (sockaddr->sa_family == AF_INET6) {
                            inet_ntop(AF_INET6, &((sockaddr_in6*)sockaddr)->sin6_addr, ipStr, sizeof(ipStr));
                        }
                        status.ipAddress = ipStr;
                    }
                    status.adapterName = descA;
                    break;
                }
            }
            pCurrAddresses = pCurrAddresses->Next;
        }
    }
    
    free(pAddresses);
    return status;
}
