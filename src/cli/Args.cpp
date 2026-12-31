#include "gitlite/cli/Args.hpp"

#include "gitlite/util/GitLiteError.hpp"

Args Args::parse(const std::vector<std::string>& input,
                 const std::set<std::string>& allowedFlags,
                 const std::set<std::string>& valueOptions) {
    Args args;
    bool onlyPaths = false;

    for (std::size_t i = 0; i < input.size(); i++) {
        const std::string& token = input[i];

        if (onlyPaths) {
            args.paths.push_back(token);
        } else if (token == "--") {
            onlyPaths = true;
        } else if (token.empty() || token[0] != '-') {
            args.positionals.push_back(token);
        } else if (allowedFlags.count(token) > 0) {
            args.flags.insert(token);
        } else {
            std::size_t equals = token.find('=');
            std::string name = token.substr(0, equals);

            if (valueOptions.count(name) == 0) {
                throw GitLiteError("unknown option: " + token);
            }
            if (args.options.count(name) > 0) {
                throw GitLiteError("option repeated: " + name);
            }

            if (equals != std::string::npos) {
                args.options[name] = token.substr(equals + 1);
            } else if (i + 1 < input.size()) {
                args.options[name] = input[++i];
            } else {
                throw GitLiteError("option needs a value: " + name);
            }
        }
    }
    return args;
}