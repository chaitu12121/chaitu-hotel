#pragma once

#include <nlohmann/json.hpp>

#include <string>

struct Room {
    std::string id;
    std::string roomNumber;
    int capacity{1};
    int occupied{0};
    std::string type;

    nlohmann::json toJson() const {
        return {
            {"room_id", id},
            {"room_number", roomNumber},
            {"capacity", capacity},
            {"occupied", occupied},
            {"available", capacity - occupied},
            {"type", type},
        };
    }
};
