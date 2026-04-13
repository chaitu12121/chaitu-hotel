#pragma once

#include <drogon/HttpController.h>

class DashboardController : public drogon::HttpController<DashboardController> {
  public:
    METHOD_LIST_BEGIN
    ADD_METHOD_TO(DashboardController::getDashboard, "/dashboard", drogon::Get, "JwtFilter");
    METHOD_LIST_END

    void getDashboard(const drogon::HttpRequestPtr &request,
                      std::function<void(const drogon::HttpResponsePtr &)> &&callback);
};
