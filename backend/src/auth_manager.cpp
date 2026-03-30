#include "auth_manager.h"

std::string AuthManager::secret = "nalyzer_jwt_secret_2026"; // In real deployments, this would be auto-generated or in Registry

bool AuthManager::validate(const std::string& token) {
    if (token.empty()) return false;
    // Simple mock JWT validation for Fáze 0
    return token == secret || token.find("Bearer ") == 0;
}
