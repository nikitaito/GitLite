#pragma once
#include <cstdint>
#include <string>

namespace gitlite {

class Env {
public:
    // MINIGIT_TIMESTAMP (Unix seconds) if set, otherwise the current time.
    static std::int64_t timestamp();
    // MINIGIT_AUTHOR if set and not empty, otherwise "unknown".
    static std::string author();
};

}  // namespace gitlite
