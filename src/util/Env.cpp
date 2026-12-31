#include "gitlite/util/Env.hpp"

#include <charconv>
#include <cstdlib>
#include <ctime>
#include <string_view>
#include <system_error>

#include "gitlite/util/GitLiteError.hpp"

namespace gitlite {

std::int64_t Env::timestamp() {
    const char* raw = std::getenv("MINIGIT_TIMESTAMP");
    if (raw == nullptr) {
        return static_cast<std::int64_t>(std::time(nullptr));
    }

    const std::string_view text(raw);
    std::int64_t value = 0;
    const auto [end, error] = std::from_chars(text.data(), text.data() + text.size(), value);
    if (error != std::errc() || end != text.data() + text.size() || value < 0) {
        throw GitLiteError("invalid MINIGIT_TIMESTAMP: expected non-negative Unix seconds");
    }
    return value;
}

std::string Env::author() {
    const char* raw = std::getenv("MINIGIT_AUTHOR");
    if (raw == nullptr || *raw == '\0') {
        return "unknown";
    }
    std::string name(raw);
    // A newline would corrupt the line-based commit serialization.
    if (name.find_first_of("\r\n") != std::string::npos) {
        throw GitLiteError("invalid MINIGIT_AUTHOR: must be a single line");
    }
    return name;
}

}  // namespace gitlite
