#pragma once

#include <drogon/HttpFilter.h>

class JwtFilter : public drogon::HttpFilter<JwtFilter> {
  public:
    void doFilter(const drogon::HttpRequestPtr &request,
                  drogon::FilterCallback &&failedCallback,
                  drogon::FilterChainCallback &&filterChainCallback) override;
};
