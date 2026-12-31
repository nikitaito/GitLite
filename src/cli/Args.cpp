#include "gitlite/cli/Args.hpp"

#include "gitlite/util/GitLiteError.hpp"

namespace gitlite {

Args Args::parse(const std::vector<std::string>& raw,
                 const std::set<std::string>& allowedFlags,
                 const std::set<std::string>& valueOptions) {
    Args args;
    for (std::size_t i = 0; i < raw.size(); ++i) {
        const std::string& token = raw[i];

        if (token == "--") {
            args.paths.assign(raw.begin() + static_cast<std::ptrdiff_t>(i) + 1, raw.end());
            break;
        }
        if (token.size() < 2 || token[0] != '-') {
            args.positionals.push_back(token);
            continue;
        }
        if (allowedFlags.count(token) != 0) {
            args.flags.insert(token);
            continue;
        }

        const std::size_t equals = token.find('=');
        const std::string name = token.substr(0, equals);
        if (valueOptions.count(name) == 0) {
            throw GitLiteError("unknown option: " + token);
        }
        if (args.options.count(name) != 0) {
            throw GitLiteError("option given more than once: " + name);
        }
        if (equals != std::string::npos) {
            args.options[name] = token.substr(equals + 1);
        } else if (i + 1 < raw.size()) {
            args.options[name] = raw[++i];
        } else {
            throw GitLiteError("option requires a value: " + name);
        }
    }
    return args;
}

}  // namespace gitlite
