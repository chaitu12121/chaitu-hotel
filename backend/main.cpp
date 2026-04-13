#include "services/AppServices.h"

#include <drogon/drogon.h>

#include <algorithm>
#include <string>
#include <thread>

namespace {
std::string normalizeLoopbackOrigin(std::string origin) {
    struct OriginAlias {
        const char *from;
        const char *to;
    };

    static const OriginAlias aliases[] = {
        {"http://127.0.0.1:", "http://localhost:"},
        {"https://127.0.0.1:", "https://localhost:"},
        {"http://[::1]:", "http://localhost:"},
        {"https://[::1]:", "https://localhost:"},
    };

    for (const auto &alias : aliases) {
        const std::string from = alias.from;
        if (origin.rfind(from, 0) == 0) {
            origin.replace(0, from.size(), alias.to);
            break;
        }
    }

    return origin;
}

bool isAllowedOrigin(const std::string &requestOrigin, const std::string &configuredOrigin) {
    if (requestOrigin.empty()) {
        return false;
    }

    return requestOrigin == configuredOrigin ||
           normalizeLoopbackOrigin(requestOrigin) == normalizeLoopbackOrigin(configuredOrigin);
}

std::string resolveCorsOrigin(const drogon::HttpRequestPtr &request, const std::string &configuredOrigin) {
    const auto requestOrigin = request->getHeader("origin");
    if (isAllowedOrigin(requestOrigin, configuredOrigin)) {
        return requestOrigin;
    }
    return configuredOrigin;
}

void setCorsHeaders(const drogon::HttpResponsePtr &response, const std::string &origin) {
    response->addHeader("Access-Control-Allow-Origin", origin);
    response->addHeader("Access-Control-Allow-Headers", "Authorization, Content-Type");
    response->addHeader("Access-Control-Allow-Methods", "GET, POST, PUT, DELETE, OPTIONS");
    response->addHeader("Access-Control-Allow-Credentials", "true");
    response->addHeader("Vary", "Origin");
}
}

int main() {
    try {
        const auto config = AppConfig::fromEnvironment();
        AppServices::instance().init(config);

        drogon::app().registerPreRoutingAdvice([origin = config.frontendOrigin](const drogon::HttpRequestPtr &request,
                                                                                drogon::AdviceCallback &&callback,
                                                                                drogon::AdviceChainCallback &&chainCallback) {
            if (request->method() == drogon::Options) {
                auto response = drogon::HttpResponse::newHttpResponse();
                response->setStatusCode(drogon::k204NoContent);
                setCorsHeaders(response, resolveCorsOrigin(request, origin));
                callback(response);
                return;
            }
            chainCallback();
        });

        drogon::app().registerPreSendingAdvice([origin = config.frontendOrigin](const drogon::HttpRequestPtr &request,
                                                                                const drogon::HttpResponsePtr &response) {
            setCorsHeaders(response, resolveCorsOrigin(request, origin));
        });

        const auto threadCount = std::max(2U, std::thread::hardware_concurrency());
        drogon::app().addListener(config.serverHost, config.serverPort);
        drogon::app().setThreadNum(static_cast<size_t>(threadCount));
        drogon::app().setLogLevel(trantor::Logger::kInfo);
        drogon::app().run();
    } catch (const std::exception &exception) {
        LOG_ERROR << "Unable to start Smart Hostel backend: " << exception.what();
        return 1;
    }

    return 0;
}
