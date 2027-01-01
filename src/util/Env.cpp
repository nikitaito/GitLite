#include "gitlite/util/Env.hpp"

#include <cstdlib>
#include <ctime>

#include "gitlite/util/GitLiteError.hpp"

static const char* readVariable(const char* name, const char* specName) {
    const char* value = std::getenv(name);
    return value != nullptr ? value : std::getenv(specName);
}

long long Env::timestamp() {
    const char* value = readVariable("GITLITE_TIMESTAMP", "MINIGIT_TIMESTAMP");
    if (value == nullptr) {
        return std::time(nullptr);
    }

    std::string text = value;
    if (text.empty() || text.size() > 18 || text.find_first_not_of("0123456789") != std::string::npos) {
        throw GitLiteError("invalid timestamp variable");
    }
    return std::stoll(text);
}

std::string Env::author() {
    const char* value = readVariable("GITLITE_AUTHOR", "MINIGIT_AUTHOR");
    if (value == nullptr || std::string(value).empty()) {
        return "unknown";
    }

    std::string name = value;
    if (name.find_first_of("\r\n") != std::string::npos) {
        throw GitLiteError("invalid author variable");
    }
    return name;
}