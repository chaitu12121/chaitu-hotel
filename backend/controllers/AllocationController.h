#pragma once

#include <drogon/HttpController.h>

class AllocationController : public drogon::HttpController<AllocationController> {
  public:
    METHOD_LIST_BEGIN
    ADD_METHOD_TO(AllocationController::allocateRoom, "/allocateRoom", drogon::Post, "JwtFilter");
    METHOD_LIST_END

    void allocateRoom(const drogon::HttpRequestPtr &request,
                      std::function<void(const drogon::HttpResponsePtr &)> &&callback);
};
