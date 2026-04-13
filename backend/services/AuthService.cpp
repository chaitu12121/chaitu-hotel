#include "services/AuthService.h"

#include "services/AppException.h"
#include "services/ValidationUtils.h"

AuthService::AuthService(const AdminSeedSettings &adminSeed,
                         HostelRepository &repository,
                         PasswordService &passwordService,
                         JwtService &jwtService)
    : adminSeed_(adminSeed),
      repository_(repository),
      passwordService_(passwordService),
      jwtService_(jwtService) {}

void AuthService::seedAdmin() {
    const auto existingAdmin = repository_.findAdminByEmail(adminSeed_.email);
    if (existingAdmin.has_value()) {
        return;
    }

    const auto hashResult = passwordService_.hashPassword(adminSeed_.password);
    AdminUser admin;
    admin.name = adminSeed_.name;
    admin.email = adminSeed_.email;
    admin.passwordHash = hashResult.hash;
    admin.passwordSalt = hashResult.salt;
    repository_.createAdmin(admin);
}

nlohmann::json AuthService::login(const std::string &email, const std::string &password) {
    if (!validation::isValidEmail(email)) {
        throw AppException(400, "Please enter a valid admin email");
    }

    const auto admin = repository_.findAdminByEmail(email);
    if (!admin.has_value()) {
        throw AppException(401, "Invalid email or password");
    }

    if (!passwordService_.verifyPassword(password, admin->passwordSalt, admin->passwordHash)) {
        throw AppException(401, "Invalid email or password");
    }

    return {
        {"token", jwtService_.generateToken(*admin)},
        {"admin", admin->toSafeJson()},
    };
}

std::optional<nlohmann::json> AuthService::verifyToken(const std::string &token) const {
    return jwtService_.verifyToken(token);
}
