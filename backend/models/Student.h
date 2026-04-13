#pragma once

#include <nlohmann/json.hpp>

#include <optional>
#include <string>

struct Student {
    std::string id;
    std::string name;
    std::string email;
    std::string phone;
    std::string course;
    int year{1};
    std::optional<std::string> roomId;

    nlohmann::json toJson() const {
        nlohmann::json payload = {
            {"id", id},
            {"name", name},
            {"email", email},
            {"phone", phone},
            {"course", course},
            {"year", year},
        };
        payload["room_id"] = roomId.has_value() ? nlohmann::json(*roomId) : nlohmann::json(nullptr);
        return payload;
    }
};
