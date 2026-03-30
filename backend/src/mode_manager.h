#pragma once
#include <string>

enum class NalyzerMode {
    CLIENT,
    SERVER,
    HYBRID
};

class ModeManager {
public:
    static void setMode(NalyzerMode mode);
    static NalyzerMode getMode();
    static bool isServer();
    static bool isClient();
};
