#pragma once

#include <cstddef>
#include <string>

struct PasswordHashResult {
    std::string hash;
    std::string salt;
};

class PasswordService {
  public:
    PasswordHashResult hashPassword(const std::string &password) const;
    bool verifyPassword(const std::string &password, const std::string &saltHex, const std::string &expectedHashHex) const;

  private:
    static std::string bytesToHex(const unsigned char *data, size_t length);
    static std::string hexToBytes(const std::string &hexValue);
};
