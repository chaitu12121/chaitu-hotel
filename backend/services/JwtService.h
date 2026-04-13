#pragma once

#include "config/AppConfig.h"
#include "models/AdminUser.h"

#include <nlohmann/json.hpp>

#include <ctime>
#include <optional>
#include <string>

class JwtService {
  public:
    explicit JwtService(const JwtSettings &settings);

    std::string generateToken(const AdminUser &admin) const;
    std::optional<nlohmann::json> verifyToken(const std::string &token) const;

  private:
    std::string base64UrlEncode(const std::string &input) const;
    std::optional<std::string> base64UrlDecode(const std::string &input) const;
    std::string sign(const std::string &payload) const;
    bool constantTimeEquals(const std::string &left, const std::string &right) const;

    JwtSettings settings_;
};
