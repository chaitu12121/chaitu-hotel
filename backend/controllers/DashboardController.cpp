#include "controllers/DashboardController.h"

#include "controllers/ResponseUtils.h"
#include "services/AppServices.h"

void DashboardController::getDashboard(const drogon::HttpRequestPtr &,
                                       std::function<void(const drogon::HttpResponsePtr &)> &&callback) {
    try {
        const auto metrics = AppServices::instance().dashboardService().getMetrics();
        response::sendJson(std::move(callback), 200, true, "Dashboard analytics fetched successfully", metrics.toJson());
    } catch (const std::exception &exception) {
        response::handleException(std::move(callback), exception);
    }
}
