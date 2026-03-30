#pragma once

class XDREngine {
public:
    // Initialize XDR Engine
    bool initialize();
    // Starts an infinite loop verifying rules
    static void startMonitoring();
};
