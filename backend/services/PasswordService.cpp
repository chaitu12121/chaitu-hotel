#include "services/PasswordService.h"

#include <openssl/evp.h>
#include <openssl/rand.h>

#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <vector>

namespace {
constexpr int kSaltLength = 16;
constexpr int kHashLength = 32;
constexpr int kIterations = 120000;
}

PasswordHashResult PasswordService::hashPassword(const std::string &password) const {
    std::vector<unsigned char> salt(kSaltLength);
    if (RAND_bytes(salt.data(), static_cast<int>(salt.size())) != 1) {
        throw std::runtime_error("Unable to generate password salt");
    }

    std::vector<unsigned char> derivedKey(kHashLength);
    if (PKCS5_PBKDF2_HMAC(password.c_str(),
                          static_cast<int>(password.size()),
                          salt.data(),
                          static_cast<int>(salt.size()),
                          kIterations,
                          EVP_sha256(),
                          static_cast<int>(derivedKey.size()),
                          derivedKey.data()) != 1) {
        throw std::runtime_error("Unable to hash password");
    }

    return {bytesToHex(derivedKey.data(), derivedKey.size()), bytesToHex(salt.data(), salt.size())};
}

bool PasswordService::verifyPassword(const std::string &password,
                                     const std::string &saltHex,
                                     const std::string &expectedHashHex) const {
    const auto salt = hexToBytes(saltHex);
    std::vector<unsigned char> derivedKey(kHashLength);
    if (PKCS5_PBKDF2_HMAC(password.c_str(),
                          static_cast<int>(password.size()),
                          reinterpret_cast<const unsigned char *>(salt.data()),
                          static_cast<int>(salt.size()),
                          kIterations,
                          EVP_sha256(),
                          static_cast<int>(derivedKey.size()),
                          derivedKey.data()) != 1) {
        return false;
    }
    return bytesToHex(derivedKey.data(), derivedKey.size()) == expectedHashHex;
}

std::string PasswordService::bytesToHex(const unsigned char *data, size_t length) {
    std::ostringstream builder;
    builder << std::hex << std::setfill('0');
    for (size_t index = 0; index < length; ++index) {
        builder << std::setw(2) << static_cast<int>(data[index]);
    }
    return builder.str();
}

std::string PasswordService::hexToBytes(const std::string &hexValue) {
    if (hexValue.size() % 2 != 0) {
        throw std::runtime_error("Invalid hex value");
    }

    std::string result;
    result.reserve(hexValue.size() / 2);
    for (size_t index = 0; index < hexValue.size(); index += 2) {
        const auto byte = static_cast<char>(std::stoi(hexValue.substr(index, 2), nullptr, 16));
        result.push_back(byte);
    }
    return result;
}
