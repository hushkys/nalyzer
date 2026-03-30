#include <iostream>
#include <winsock2.h>
#include <windows.h>
#include <ws2tcpip.h>
#include <iphlpapi.h>
#include <thread>
#include <chrono>

// Backend modules
#include "server.h"
#include "db_manager.h"
#include "xdr_engine.h"
#include "firewall_manager.h"
#include "antivirus_engine.h"
#include "rdp_handler.h"
#include "event_log_monitor.h"
#include "domain_blocker.h"
#include "packet_sniffer.h"
#include "threat_intel_manager.h"

#ifdef _MSC_VER
#pragma comment(lib, "ws2_32.lib")
#pragma comment(lib, "iphlpapi.lib")
#endif

int main(int argc, char* argv[])
{
    std::cout << "========================================" << std::endl;
    std::cout << "  Nalyzer+ Security Center Backend v3.0" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << std::endl;

    // Initialize Winsock
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        std::cerr << "[ERROR] WSAStartup failed" << std::endl;
        return 1;
    }

    std::cout << "[INFO] Initializing security modules..." << std::endl;

    // Initialize database
    if (!DBManager::initialize()) {
        std::cerr << "[ERROR] Failed to initialize database" << std::endl;
        WSACleanup();
        return 1;
    }
    std::cout << "[OK] Database initialized" << std::endl;

    // Initialize RDP Handler
    if (!RDPHandler::init()) {
        std::cerr << "[WARNING] Failed to initialize RDP Handler (GDI+)" << std::endl;
    } else {
        std::cout << "[OK] RDP Handler initialized" << std::endl;
    }

    // Initialize XDR Engine
    XDREngine xdrEngine;
    if (!xdrEngine.initialize()) {
        std::cerr << "[ERROR] Failed to initialize XDR Engine" << std::endl;
        WSACleanup();
        return 1;
    }
    std::cout << "[OK] XDR Engine initialized" << std::endl;

    // Initialize Firewall Manager
    FirewallManager firewallManager;
    if (!firewallManager.initialize()) {
        std::cerr << "[WARNING] Firewall Manager initialization failed" << std::endl;
    } else {
        std::cout << "[OK] Firewall Manager initialized" << std::endl;
    }

    // Initialize Antivirus Engine
    AntivirusEngine avEngine;
    if (!avEngine.initialize()) {
        std::cerr << "[WARNING] Antivirus Engine initialization failed" << std::endl;
    } else {
        std::cout << "[OK] Antivirus Engine initialized" << std::endl;
    }

    // Initialize SIEM (Event Log Monitor)
    EventLogMonitor::start();
    DomainBlocker::init();
    ThreatIntelManager::start();
    PacketSniffer::start();
    std::cout << "[OK] Packet Sniffer started" << std::endl;
    std::cout << "[OK] Threat Intelligence Feed initialized" << std::endl;
    std::cout << "[OK] Web Filter and DNS Blocker initialized" << std::endl;
    std::cout << "[OK] SIEM Event Log Monitor started" << std::endl;

    std::thread logCleanupThread([]() {
        while (true) {
            int days = std::stoi(DBManager::getSetting("log_retention_days", "7"));
            DBManager::cleanupOldLogs(days);
            DBManager::cleanupOldTelemetry(days);
            std::this_thread::sleep_for(std::chrono::hours(1));
        }
    });
    logCleanupThread.detach();


    // Start HTTP server
    std::cout << std::endl << "[INFO] Starting HTTP server on port 8080..." << std::endl;
    Server server(8080);
    if (!server.start()) {
        std::cerr << "[ERROR] Failed to start HTTP server" << std::endl;
        WSACleanup();
        return 1;
    }
    std::cout << "[OK] HTTP server started on port 8080" << std::endl;

    std::cout << std::endl << "========================================" << std::endl;
    std::cout << "  Backend ready. Press Ctrl+C to stop." << std::endl;
    std::cout << "========================================" << std::endl;

    // Main loop
    while (true) {
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }

    // Cleanup
    RDPHandler::cleanup();
    server.stop();
    WSACleanup();

    return 0;
}
