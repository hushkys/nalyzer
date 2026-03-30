#pragma once

class EventLogger {
public:
    // Starts an asynchronous loop that reads Windows Event Logs (e.g. Security) and pushes to SIEM SQLite DB
    static void startMonitoring();
};
