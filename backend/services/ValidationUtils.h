#pragma once

#include "services/AppException.h"

#include <nlohmann/json.hpp>

#include <algorithm>
#include <cctype>
#include <regex>
#include <set>
#include <string>

namespace validation {

inline std::string requireString(const nlohmann::json &payload, const std::string &fieldName) {
    if (!payload.contains(fieldName) || !payload[fieldName].is_string()) {
        throw AppException(400, fieldName + " is required");
    }

    const auto value = payload[fieldName].get<std::string>();
    if (value.empty()) {
        throw AppException(400, fieldName + " cannot be empty");
    }
    return value;
}

inline int requireInt(const nlohmann::json &payload, const std::string &fieldName) {
    if (!payload.contains(fieldName) || !payload[fieldName].is_number_integer()) {
        throw AppException(400, fieldName + " must be an integer");
    }
    return payload[fieldName].get<int>();
}

inline double requireDouble(const nlohmann::json &payload, const std::string &fieldName) {
    if (!payload.contains(fieldName) || !payload[fieldName].is_number()) {
        throw AppException(400, fieldName + " must be numeric");
    }
    return payload[fieldName].get<double>();
}

inline std::string normalizeLower(std::string value) {
    std::transform(value.begin(), value.end(), value.begin(), [](unsigned char character) {
        return static_cast<char>(std::tolower(character));
    });
    return value;
}

inline bool isValidEmail(const std::string &value) {
    static const std::regex emailPattern(R"(^[\w.%+\-]+@[\w.\-]+\.[A-Za-z]{2,}$)");
    return std::regex_match(value, emailPattern);
}

inline bool isIsoDate(const std::string &value) {
    static const std::regex datePattern(R"(^\d{4}-\d{2}-\d{2}$)");
    return std::regex_match(value, datePattern);
}

inline bool isAllowedValue(const std::string &value, const std::set<std::string> &allowedValues) {
    return allowedValues.find(value) != allowedValues.end();
}

}  // namespace validation
