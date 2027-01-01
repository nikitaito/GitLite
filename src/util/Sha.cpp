#include "gitlite/util/Sha.hpp"

#include <openssl/sha.h>

std::string Sha::hex(const std::string& data) {
    unsigned char digest[SHA256_DIGEST_LENGTH];
    SHA256(reinterpret_cast<const unsigned char*>(data.data()), data.size(), digest);

    const std::string digits = "0123456789abcdef";
    std::string result;
    for (unsigned char byte : digest) {
        result += digits[byte / 16];
        result += digits[byte % 16];
    }
    return result;
}