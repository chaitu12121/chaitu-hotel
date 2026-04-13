#include "controllers/FeeController.h"

#include "controllers/ResponseUtils.h"
#include "services/AppServices.h"

void FeeController::addFee(const drogon::HttpRequestPtr &request,
                           std::function<void(const drogon::HttpResponsePtr &)> &&callback) {
    try {
        const auto payload = response::requireJsonBody(request);
        const auto fee = AppServices::instance().feeService().addFee(payload);
        response::sendJson(std::move(callback), 201, true, "Fee added successfully", fee);
    } catch (const std::exception &exception) {
        response::handleException(std::move(callback), exception);
    }
}

void FeeController::getFees(const drogon::HttpRequestPtr &,
                            std::function<void(const drogon::HttpResponsePtr &)> &&callback) {
    try {
        const auto fees = AppServices::instance().feeService().getFees();
        nlohmann::json payload = nlohmann::json::array();
        for (const auto &fee : fees) {
            payload.push_back(fee.toJson());
        }
        response::sendJson(std::move(callback), 200, true, "Fees fetched successfully", payload);
    } catch (const std::exception &exception) {
        response::handleException(std::move(callback), exception);
    }
}
