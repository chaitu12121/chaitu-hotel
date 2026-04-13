#pragma once

#include <nlohmann/json.hpp>

#include <string>

struct Fee {
    std::string id;
    std::string studentId;
    double amount{0.0};
    std::string dueDate;
    std::string status;

    nlohmann::json toJson() const {
        return {
            {"id", id},
            {"student_id", studentId},
            {"amount", amount},
            {"due_date", dueDate},
            {"status", status},
        };
    }
};
