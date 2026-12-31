#pragma once
#include <string>
#include <string_view>

namespace gitlite {

class Sha {
public:
    // SHA-256 of the raw bytes, as 64 lowercase hex characters.
    static std::string hex(std::string_view data);
};

}  // namespace gitlite
