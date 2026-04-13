#pragma once

#include "config/AppConfig.h"
#include "db/HostelRepository.h"
#include "services/JwtService.h"
#include "services/PasswordService.h"

#include <nlohmann/json.hpp>

#include <optional>
#include <string>

class AuthService {
  public:
    AuthService(const AdminSeedSettings &adminSeed,
                HostelRepository &repository,
                PasswordService &passwordService,
                JwtService &jwtService);

    void seedAdmin();
    nlohmann::json login(const std::string &email, const std::string &password);
    std::optional<nlohmann::json> verifyToken(const std::string &token) const;

  private:
    AdminSeedSettings adminSeed_;
    HostelRepository &repository_;
    PasswordService &passwordService_;
    JwtService &jwtService_;
};
