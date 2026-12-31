#pragma once
#include <stdexcept>
#include <string>

namespace gitlite {

// Expected, user-facing failure. Only the CLI layer catches it.
class GitLiteError : public std::runtime_error {
public:
    explicit GitLiteError(const std::string& message) : std::runtime_error(message) {}
};

}  // namespace gitlite
