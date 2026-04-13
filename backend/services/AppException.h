#pragma once

#include <stdexcept>
#include <string>

class AppException : public std::runtime_error {
  public:
    AppException(int statusCode, const std::string &message)
        : std::runtime_error(message), statusCode_(statusCode) {}

    int statusCode() const noexcept {
        return statusCode_;
    }

  private:
    int statusCode_;
};
