#pragma once

#include <drogon/HttpController.h>

class RoomController : public drogon::HttpController<RoomController> {
  public:
    METHOD_LIST_BEGIN
    ADD_METHOD_TO(RoomController::addRoom, "/addRoom", drogon::Post, "JwtFilter");
    ADD_METHOD_TO(RoomController::getRooms, "/rooms", drogon::Get, "JwtFilter");
    METHOD_LIST_END

    void addRoom(const drogon::HttpRequestPtr &request,
                 std::function<void(const drogon::HttpResponsePtr &)> &&callback);
    void getRooms(const drogon::HttpRequestPtr &request,
                  std::function<void(const drogon::HttpResponsePtr &)> &&callback);
};
