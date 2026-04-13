#include "services/JwtService.h"

#include <openssl/hmac.h>

#include <array>
#include <cstddef>
#include <chrono>
#include <ctime>
#include <optional>
#include <string>

namespace {
constexpr std::array<char, 64> kBase64Alphabet{
    'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M', 'N', 'O', 'P',
    'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z', 'a', 'b', 'c', 'd', 'e', 'f',
    'g', 'h', 'i', 'j', 'k', 'l', 'm', 'n', 'o', 'p', 'q', 'r', 's', 't', 'u', 'v',
    'w', 'x', 'y', 'z', '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', '+', '/'};

int decodeValue(const char input) {
    if (input >= 'A' && input <= 'Z') {
        return input - 'A';
    }
    if (input >= 'a' && input <= 'z') {
        return input - 'a' + 26;
    }
    if (input >= '0' && input <= '9') {
        return input - '0' + 52;
    }
    if (input == '+') {
        return 62;
    }
    if (input == '/') {
        return 63;
    }
    return -1;
}
}

JwtService::JwtService(const JwtSettings &settings) : settings_(settings) {}

std::string JwtService::generateToken(const AdminUser &admin) const {
    const auto now = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
    const auto expiresAt = now + settings_.expiryMinutes * 60;

    const nlohmann::json header = {
        {"alg", "HS256"},
        {"typ", "JWT"},
    };
    const nlohmann::json payload = {
        {"sub", admin.id},
        {"name", admin.name},
        {"email", admin.email},
        {"iss", settings_.issuer},
        {"iat", now},
        {"exp", expiresAt},
    };

    const auto encodedHeader = base64UrlEncode(header.dump());
    const auto encodedPayload = base64UrlEncode(payload.dump());
    const auto signingInput = encodedHeader + "." + encodedPayload;
    return signingInput + "." + sign(signingInput);
}

std::optional<nlohmann::json> JwtService::verifyToken(const std::string &token) const {
    const auto firstDot = token.find('.');
    const auto secondDot = token.find('.', firstDot == std::string::npos ? 0 : firstDot + 1);
    if (firstDot == std::string::npos || secondDot == std::string::npos) {
        return std::nullopt;
    }

    const auto encodedPayload = token.substr(firstDot + 1, secondDot - firstDot - 1);
    const auto signature = token.substr(secondDot + 1);
    const auto signingInput = token.substr(0, secondDot);
    if (!constantTimeEquals(signature, sign(signingInput))) {
        return std::nullopt;
    }

    const auto decodedPayload = base64UrlDecode(encodedPayload);
    if (!decodedPayload.has_value()) {
        return std::nullopt;
    }

    const auto payload = nlohmann::json::parse(*decodedPayload, nullptr, false);
    if (payload.is_discarded()) {
        return std::nullopt;
    }

    const auto now = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
    if (!payload.contains("iss") || payload["iss"].get<std::string>() != settings_.issuer) {
        return std::nullopt;
    }
    if (!payload.contains("exp") || payload["exp"].get<long long>() < now) {
        return std::nullopt;
    }
    return std::optional<nlohmann::json>(payload);
}

std::string JwtService::base64UrlEncode(const std::string &input) const {
    std::string encoded;
    encoded.reserve(((input.size() + 2) / 3) * 4);

    for (size_t index = 0; index < input.size(); index += 3) {
        const unsigned int octetA = static_cast<unsigned char>(input[index]);
        const unsigned int octetB = index + 1 < input.size() ? static_cast<unsigned char>(input[index + 1]) : 0;
        const unsigned int octetC = index + 2 < input.size() ? static_cast<unsigned char>(input[index + 2]) : 0;
        const unsigned int triple = (octetA << 16U) | (octetB << 8U) | octetC;

        encoded.push_back(kBase64Alphabet[(triple >> 18U) & 0x3FU]);
        encoded.push_back(kBase64Alphabet[(triple >> 12U) & 0x3FU]);
        encoded.push_back(index + 1 < input.size() ? kBase64Alphabet[(triple >> 6U) & 0x3FU] : '=');
        encoded.push_back(index + 2 < input.size() ? kBase64Alphabet[triple & 0x3FU] : '=');
    }

    for (auto &character : encoded) {
        if (character == '+') {
            character = '-';
        } else if (character == '/') {
            character = '_';
        }
    }
    while (!encoded.empty() && encoded.back() == '=') {
        encoded.pop_back();
    }
    return encoded;
}

std::optional<std::string> JwtService::base64UrlDecode(const std::string &input) const {
    std::string normalized = input;
    for (auto &character : normalized) {
        if (character == '-') {
            character = '+';
        } else if (character == '_') {
            character = '/';
        }
    }
    while (normalized.size() % 4 != 0) {
        normalized.push_back('=');
    }

    std::string decoded;
    decoded.reserve((normalized.size() / 4) * 3);
    for (size_t index = 0; index < normalized.size(); index += 4) {
        const int sextetA = normalized[index] == '=' ? 0 : decodeValue(normalized[index]);
        const int sextetB = normalized[index + 1] == '=' ? 0 : decodeValue(normalized[index + 1]);
        const int sextetC = normalized[index + 2] == '=' ? 0 : decodeValue(normalized[index + 2]);
        const int sextetD = normalized[index + 3] == '=' ? 0 : decodeValue(normalized[index + 3]);
        if (sextetA < 0 || sextetB < 0 || sextetC < 0 || sextetD < 0) {
            return std::nullopt;
        }

        const unsigned int triple = (static_cast<unsigned int>(sextetA) << 18U) |
                                    (static_cast<unsigned int>(sextetB) << 12U) |
                                    (static_cast<unsigned int>(sextetC) << 6U) |
                                    static_cast<unsigned int>(sextetD);

        decoded.push_back(static_cast<char>((triple >> 16U) & 0xFFU));
        if (normalized[index + 2] != '=') {
            decoded.push_back(static_cast<char>((triple >> 8U) & 0xFFU));
        }
        if (normalized[index + 3] != '=') {
            decoded.push_back(static_cast<char>(triple & 0xFFU));
        }
    }
    return decoded;
}

std::string JwtService::sign(const std::string &payload) const {
    unsigned int digestLength = 0;
    unsigned char digest[EVP_MAX_MD_SIZE];

    HMAC(EVP_sha256(),
         settings_.secret.data(),
         static_cast<int>(settings_.secret.size()),
         reinterpret_cast<const unsigned char *>(payload.data()),
         payload.size(),
         digest,
         &digestLength);

    return base64UrlEncode(std::string(reinterpret_cast<char *>(digest), digestLength));
}

bool JwtService::constantTimeEquals(const std::string &left, const std::string &right) const {
    if (left.size() != right.size()) {
        return false;
    }

    unsigned char difference = 0;
    for (size_t index = 0; index < left.size(); ++index) {
        difference |= static_cast<unsigned char>(left[index] ^ right[index]);
    }
    return difference == 0;
}
