#pragma once
#include <string>
#include <vector>

class AuthManager {
public:
    static bool validate(const std::string& token);
    static std::string generateToken(); // Future
private:
    static std::string secret;
};
