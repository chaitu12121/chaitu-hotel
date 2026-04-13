#include "config/AppConfig.h"

#include <cstdlib>
#include <filesystem>
#include <fstream>

#ifdef _WIN32
#include <Windows.h>
#endif

AppConfig AppConfig::fromEnvironment() {
    loadDotEnvFiles();

    AppConfig config;
    config.serverHost = getEnvOrDefault("SERVER_HOST", "0.0.0.0");
    config.serverPort = getEnvIntOrDefault("SERVER_PORT", 8080);
    config.frontendOrigin = getEnvOrDefault("FRONTEND_ORIGIN", "http://localhost:5173");

    config.mongo.uri = getEnvOrDefault("MONGODB_URI", "mongodb://localhost:27017");
    config.mongo.databaseName = getEnvOrDefault("MONGODB_DB", "smart_hostel");

    config.jwt.secret = getEnvOrDefault("JWT_SECRET", "replace-this-secret-in-production");
    config.jwt.issuer = getEnvOrDefault("JWT_ISSUER", "smart-hostel-management-system");
    config.jwt.expiryMinutes = getEnvIntOrDefault("JWT_EXPIRY_MINUTES", 120);

    config.adminSeed.name = getEnvOrDefault("ADMIN_NAME", "Hostel Admin");
    config.adminSeed.email = getEnvOrDefault("ADMIN_EMAIL", "admin@hostel.com");
    config.adminSeed.password = getEnvOrDefault("ADMIN_PASSWORD", "Admin@123");
    return config;
}

void AppConfig::loadDotEnvFiles() {
    const auto currentPath = std::filesystem::current_path();
    const std::vector<std::filesystem::path> candidates = {
        currentPath / ".env",
        currentPath.parent_path() / ".env",
        currentPath.parent_path().parent_path() / ".env",
    };

    for (const auto &candidate : candidates) {
        if (std::filesystem::exists(candidate)) {
            loadDotEnvFile(candidate.string());
            break;
        }
    }
}

void AppConfig::loadDotEnvFile(const std::string &filePath) {
    std::ifstream input(filePath);
    if (!input.is_open()) {
        return;
    }

    std::string line;
    while (std::getline(input, line)) {
        const auto trimmedLine = trim(line);
        if (trimmedLine.empty() || trimmedLine[0] == '#') {
            continue;
        }

        const auto separator = trimmedLine.find('=');
        if (separator == std::string::npos) {
            continue;
        }

        const auto key = trim(trimmedLine.substr(0, separator));
        auto value = trim(trimmedLine.substr(separator + 1));
        if (key.empty()) {
            continue;
        }

        if (value.size() >= 2 &&
            ((value.front() == '"' && value.back() == '"') ||
             (value.front() == '\'' && value.back() == '\''))) {
            value = value.substr(1, value.size() - 2);
        }

        if (std::getenv(key.c_str()) != nullptr) {
            continue;
        }

#ifdef _WIN32
        _putenv_s(key.c_str(), value.c_str());
#else
        setenv(key.c_str(), value.c_str(), 0);
#endif
    }
}

std::string AppConfig::trim(const std::string &value) {
    const auto start = value.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) {
        return "";
    }

    const auto end = value.find_last_not_of(" \t\r\n");
    return value.substr(start, end - start + 1);
}

std::string AppConfig::getEnvOrDefault(const char *key, const std::string &defaultValue) {
    const char *value = std::getenv(key);
    return value == nullptr ? defaultValue : std::string(value);
}

int AppConfig::getEnvIntOrDefault(const char *key, int defaultValue) {
    const char *value = std::getenv(key);
    return value == nullptr ? defaultValue : std::atoi(value);
}
