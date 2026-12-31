#pragma once
#include <map>
#include <set>
#include <string>
#include <vector>

namespace gitlite {

// Parsed command-line arguments of a single command.
struct Args {
    std::set<std::string> flags;                 // e.g. "--force"
    std::map<std::string, std::string> options;  // e.g. "-m" -> "msg", "--order" -> "date"
    std::vector<std::string> positionals;
    std::vector<std::string> paths;              // everything after "--"

    // Accepts "-m value" and "--order=value". Throws GitLiteError on bad input.
    static Args parse(const std::vector<std::string>& raw,
                      const std::set<std::string>& allowedFlags = {},
                      const std::set<std::string>& valueOptions = {});
};

}  // namespace gitlite
