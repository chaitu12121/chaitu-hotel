#pragma once

#include <nlohmann/json.hpp>

#include <string>
#include <vector>

struct DashboardSlice {
    std::string label;
    double value{0.0};

    nlohmann::json toJson() const {
        return {
            {"label", label},
            {"value", value},
        };
    }
};

struct DashboardMetrics {
    long long totalStudents{0};
    long long totalRooms{0};
    long long availableRooms{0};
    long long availableBeds{0};
    double revenueCollected{0.0};
    std::vector<DashboardSlice> revenueByMonth;
    std::vector<DashboardSlice> occupancyByType;
    std::vector<DashboardSlice> feesByStatus;

    nlohmann::json toJson() const {
        nlohmann::json payload = {
            {"totalStudents", totalStudents},
            {"totalRooms", totalRooms},
            {"availableRooms", availableRooms},
            {"availableBeds", availableBeds},
            {"revenueCollected", revenueCollected},
            {"revenueByMonth", nlohmann::json::array()},
            {"occupancyByType", nlohmann::json::array()},
            {"feesByStatus", nlohmann::json::array()},
        };

        for (const auto &item : revenueByMonth) {
            payload["revenueByMonth"].push_back(item.toJson());
        }
        for (const auto &item : occupancyByType) {
            payload["occupancyByType"].push_back(item.toJson());
        }
        for (const auto &item : feesByStatus) {
            payload["feesByStatus"].push_back(item.toJson());
        }
        return payload;
    }
};
