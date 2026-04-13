#include "controllers/RoomController.h"

#include "controllers/ResponseUtils.h"
#include "services/AppServices.h"

void RoomController::addRoom(const drogon::HttpRequestPtr &request,
                             std::function<void(const drogon::HttpResponsePtr &)> &&callback) {
    try {
        const auto payload = response::requireJsonBody(request);
        const auto room = AppServices::instance().roomService().addRoom(payload);
        response::sendJson(std::move(callback), 201, true, "Room added successfully", room);
    } catch (const std::exception &exception) {
        response::handleException(std::move(callback), exception);
    }
}

void RoomController::getRooms(const drogon::HttpRequestPtr &,
                              std::function<void(const drogon::HttpResponsePtr &)> &&callback) {
    try {
        const auto rooms = AppServices::instance().roomService().getRooms();
        nlohmann::json payload = nlohmann::json::array();
        for (const auto &room : rooms) {
            payload.push_back(room.toJson());
        }
        response::sendJson(std::move(callback), 200, true, "Rooms fetched successfully", payload);
    } catch (const std::exception &exception) {
        response::handleException(std::move(callback), exception);
    }
}
