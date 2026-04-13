#pragma once

#include <drogon/HttpController.h>

class FeeController : public drogon::HttpController<FeeController> {
  public:
    METHOD_LIST_BEGIN
    ADD_METHOD_TO(FeeController::addFee, "/addFee", drogon::Post, "JwtFilter");
    ADD_METHOD_TO(FeeController::getFees, "/fees", drogon::Get, "JwtFilter");
    METHOD_LIST_END

    void addFee(const drogon::HttpRequestPtr &request,
                std::function<void(const drogon::HttpResponsePtr &)> &&callback);
    void getFees(const drogon::HttpRequestPtr &request,
                 std::function<void(const drogon::HttpResponsePtr &)> &&callback);
};
