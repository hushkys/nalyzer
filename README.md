
  _   _   _   _   _   _   _   _  
 / \ / \ / \ / \ / \ / \ / \ / \ 
( N | A | L | Y | Z | E | R | + )
 \_/ \_/ \_/ \_/ \_/ \_/ \_/ \_/ 

[![C++](https://img.shields.io/badge/Language-C%2B%2B20-blue.svg)](https://isocpp.org/)
[![Qt](https://img.shields.io/badge/Framework-Qt%206.11-green.svg)](https://www.qt.io/)
[![Platform](https://img.shields.io/badge/Platform-Windows-lightgrey.svg)](https://www.microsoft.com/windows)
[![React](https://img.shields.io/badge/Frontend-React%20%2B%20Vite-blue.svg)](https://reactjs.org/)
[![Build](https://img.shields.io/badge/Build-MSVC%202022-orange.svg)](https://visualstudio.microsoft.com/)

NALYZER+ is a high-performance, enterprise-grade security and monitoring suite engineered in C++. It combines advanced threat detection, real-time system monitoring, and network analysis into a unified, high-performance platform. By leveraging machine learning and heuristic analysis, NALYZER+ provides a robust defense against modern cyber threats.

---

### Core Components and Functionality

#### 1. XDR (Extended Detection and Response) Engine
The heart of NALYZER+ is its enhanced XDR engine, providing holistic visibility across the system.
- **Incident Correlation:** Automatically groups related security events into manageable incidents.
- **Threat Indicators:** Tracks IPs, domains, hashes, and URLs with confidence scoring and severity levels.
- **Correlation Rules:** Sophisticated logic for detecting complex attack patterns within a specified time window.
- **Mitigation Workflow:** Integrated lifecycle for incident containment, eradication, and recovery.

#### 2. Advanced Antivirus Engine
A multi-layered defense system combining traditional and modern detection methods.
- **ML-Driven Analysis:** Integration with TensorFlow Lite for predictive malware family identification.
- **Heuristic Engine:** Detects zero-day threats through suspicious behavior patterns.
- **Sandboxed Execution:** Safely analyzes suspicious files in an isolated environment to observe behavior.
- **Signature-Based Scanning:** Rapid identification of known threats using an optimized signature database.

#### 3. Network Security & Analysis
Comprehensive control and monitoring of all network traffic.
- **Firewall Manager:** Low-level Windows firewall integration for rule-based traffic filtering.
- **Packet Sniffer:** Real-time capture and analysis of network packets for deep-dive diagnostics.
- **DNS Server & Domain Blocker:** Integrated DNS control to prevent access to malicious or blacklisted domains.
- **VPN & RDP Monitoring:** Specialized tracking for remote access points to detect unauthorized entry.

#### 4. Vulnerability Management
Proactive identification of system weaknesses.
- **CVE Scanner:** Automated scanning for Common Vulnerabilities and Exposures across installed software.
- **Security Scanner:** Evaluates system configuration against security best practices and hardening standards.
- **Threat Intelligence Manager:** Synchronizes with global threat feeds to keep detection capabilities current.

#### 5. System Monitoring & Telemetry
Deep visibility into OS-level operations.
- **Real-Time Resource Tracking:** High-frequency monitoring of CPU, memory, and disk I/O.
- **Process Model:** Detailed analysis of running processes, their parentage, and resource consumption.
- **Event Log Monitor:** Watches Windows Event Logs for security-critical entries in real-time.
- **Telemetry Engine:** Aggregates system data for long-term trend analysis and anomaly detection.

#### 6. Web & Content Filtering
Advanced protection for web-based activities.
- **Web Filter Hack Engine:** Sophisticated content filtering and injection prevention.
- **Domain Blacklisting:** Real-time blocking of malicious web entities.

---

### Architecture

NALYZER+ utilizes a decoupled architecture for maximum stability and performance.

- **Backend (C++):** A high-performance core utilizing modern C++20, Windows APIs (Win32/PSAPI), and Qt 6.11. It handles all security logic, data processing, and hardware-level interactions.
- **Frontend (React/TypeScript):** A modern, responsive dashboard built with React and TailwindCSS, served by an embedded high-performance C++ web server.
- **Communication:** A specialized Backend Bridge facilitates seamless, low-latency communication between the C++ core and the web-based UI.

---

### Build and Deployment

#### Prerequisites
- **Visual Studio 2022** (or C++ Build Tools)
- **Qt 6.11+**
- **Node.js & npm**
- **Inno Setup 6** (for installer generation)

#### Build Process
1. Configure the version in `installer\NalyzerSetup.iss` (`#define MyAppVersion "X.Y.Z"`).
2. Execute the primary build script:
   ```cmd
   Build Release.bat
   ```
3. The build script automates:
   - Frontend compilation (Vite/React).
   - Backend C++ compilation (MSVC).
   - Resource bundling.
   - Installer generation via Inno Setup.

#### Output
The finalized, signed installer will be located in: `output\NalyzerPlus-Setup-{version}.exe`

---

### Technical Specifications
- **Persistence:** SQLite3 for lightweight, high-performance local data storage.
- **Networking:** Custom HTTP server implementation with `httplib.h` and JSON serialization via `nlohmann/json`.
- **UI Rendering:** Qt 6.11 QML engine for hardware-accelerated interface components.
- **Scanning:** Multi-threaded architecture for non-blocking real-time protection.

---

Designed and engineered for high-security environments.
