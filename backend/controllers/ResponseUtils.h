#pragma once

#include "services/AppException.h"

#include <drogon/HttpResponse.h>
#include <nlohmann/json.hpp>

#include <functional>
#include <string>

namespace response {

using Callback = std::function<void(const drogon::HttpResponsePtr &)>;

inline void sendJson(Callback &&callback,
                     int statusCode,
                     bool success,
                     const std::string &message,
                     const nlohmann::json &data = nlohmann::json::object()) {
    nlohmann::json payload = {
        {"success", success},
        {"message", message},
        {"data", data},
    };

    auto response = drogon::HttpResponse::newHttpResponse();
    response->setStatusCode(static_cast<drogon::HttpStatusCode>(statusCode));
    response->setContentTypeCode(drogon::CT_APPLICATION_JSON);
    response->setBody(payload.dump(2));
    callback(response);
}

inline nlohmann::json requireJsonBody(const drogon::HttpRequestPtr &request) {
    const auto json = request->getJsonObject();
    if (json == nullptr) {
        throw AppException(400, "Request body must be valid JSON");
    }
    return nlohmann::json::parse(json->toStyledString(), nullptr, false);
}

inline void handleException(Callback &&callback, const std::exception &exception) {
    if (const auto *appException = dynamic_cast<const AppException *>(&exception)) {
        sendJson(std::move(callback), appException->statusCode(), false, appException->what());
        return;
    }
    sendJson(std::move(callback), 500, false, exception.what());
}

}  // namespace response
