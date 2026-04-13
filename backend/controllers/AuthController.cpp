#include "controllers/AuthController.h"

#include "controllers/ResponseUtils.h"
#include "services/AppServices.h"

void AuthController::login(const drogon::HttpRequestPtr &request,
                           std::function<void(const drogon::HttpResponsePtr &)> &&callback) {
    try {
        const auto payload = response::requireJsonBody(request);
        const auto email = payload.contains("email") && payload["email"].is_string() ? payload["email"].get<std::string>() : "";
        const auto password =
            payload.contains("password") && payload["password"].is_string() ? payload["password"].get<std::string>() : "";

        const auto result = AppServices::instance().authService().login(email, password);
        response::sendJson(std::move(callback), 200, true, "Login successful", result);
    } catch (const std::exception &exception) {
        response::handleException(std::move(callback), exception);
    }
}
