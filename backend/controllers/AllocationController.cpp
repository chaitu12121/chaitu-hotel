#include "controllers/AllocationController.h"

#include "controllers/ResponseUtils.h"
#include "services/AppServices.h"

void AllocationController::allocateRoom(const drogon::HttpRequestPtr &request,
                                        std::function<void(const drogon::HttpResponsePtr &)> &&callback) {
    try {
        const auto payload = response::requireJsonBody(request);
        const auto result = AppServices::instance().allocationService().allocateRoom(payload);
        response::sendJson(std::move(callback), 200, true, "Room allocated successfully", result);
    } catch (const std::exception &exception) {
        response::handleException(std::move(callback), exception);
    }
}
