#include "gitlite/util/Env.hpp"

#include <cstdlib>
#include <ctime>

#include "gitlite/util/GitLiteError.hpp"

long long Env::timestamp() {
    const char* value = std::getenv("MINIGIT_TIMESTAMP");
    if (value == nullptr) {
        return std::time(nullptr);
    }

    std::string text = value;
    if (text.empty() || text.size() > 18 || text.find_first_not_of("0123456789") != std::string::npos) {
        throw GitLiteError("invalid MINIGIT_TIMESTAMP");
    }
    return std::stoll(text);
}

std::string Env::author() {
    const char* value = std::getenv("MINIGIT_AUTHOR");
    if (value == nullptr || std::string(value).empty()) {
        return "unknown";
    }

    std::string name = value;
    if (name.find_first_of("\r\n") != std::string::npos) {
        throw GitLiteError("invalid MINIGIT_AUTHOR");
    }
    return name;
}