#pragma once

#include <string>
#include <vector>

struct MongoSettings {
    std::string uri;
    std::string databaseName;
};

struct JwtSettings {
    std::string secret;
    std::string issuer;
    int expiryMinutes;
};

struct AdminSeedSettings {
    std::string name;
    std::string email;
    std::string password;
};

class AppConfig {
  public:
    static AppConfig fromEnvironment();

    std::string serverHost;
    int serverPort;
    std::string frontendOrigin;
    MongoSettings mongo;
    JwtSettings jwt;
    AdminSeedSettings adminSeed;

  private:
    static void loadDotEnvFiles();
    static void loadDotEnvFile(const std::string &filePath);
    static std::string trim(const std::string &value);
    static std::string getEnvOrDefault(const char *key, const std::string &defaultValue);
    static int getEnvIntOrDefault(const char *key, int defaultValue);
};
