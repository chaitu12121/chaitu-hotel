#include "filters/JwtFilter.h"

#include "controllers/ResponseUtils.h"
#include "services/AppServices.h"

void JwtFilter::doFilter(const drogon::HttpRequestPtr &request,
                         drogon::FilterCallback &&failedCallback,
                         drogon::FilterChainCallback &&filterChainCallback) {
    const auto authorizationHeader = request->getHeader("Authorization");
    if (authorizationHeader.empty() || authorizationHeader.rfind("Bearer ", 0) != 0) {
        response::sendJson(std::move(failedCallback), 401, false, "Missing or invalid Authorization header");
        return;
    }

    const auto token = authorizationHeader.substr(7);
    const auto payload = AppServices::instance().authService().verifyToken(token);
    if (!payload.has_value()) {
        response::sendJson(std::move(failedCallback), 401, false, "JWT token is invalid or expired");
        return;
    }

    filterChainCallback();
}
