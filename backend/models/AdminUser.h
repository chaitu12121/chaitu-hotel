#pragma once

#include <nlohmann/json.hpp>

#include <string>

struct AdminUser {
    std::string id;
    std::string name;
    std::string email;
    std::string passwordHash;
    std::string passwordSalt;

    nlohmann::json toSafeJson() const {
        return {
            {"id", id},
            {"name", name},
            {"email", email},
        };
    }
};
