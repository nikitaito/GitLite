#include "gitlite/cli/CommandDispatcher.hpp"

#include <exception>
#include <utility>

#include "gitlite/util/GitLiteError.hpp"

namespace gitlite {

void CommandDispatcher::add(const std::string& name, Handler handler) {
    handlers_[name] = std::move(handler);
}

int CommandDispatcher::run(const std::vector<std::string>& args, std::ostream& err) const {
    if (args.empty()) {
        printUsage(err);
        return 1;
    }

    const auto found = handlers_.find(args.front());
    if (found == handlers_.end()) {
        err << "error: unknown command: " << args.front() << '\n';
        printUsage(err);
        return 1;
    }

    try {
        return found->second({args.begin() + 1, args.end()});
    } catch (const GitLiteError& error) {
        err << "error: " << error.what() << '\n';
        return 1;
    } catch (const std::exception& error) {
        err << "fatal: " << error.what() << '\n';
        return 2;
    }
}

void CommandDispatcher::printUsage(std::ostream& err) const {
    err << "usage: gitlite <command> [args]\ncommands:";
    for (const auto& entry : handlers_) {
        err << ' ' << entry.first;
    }
    err << '\n';
}

}  // namespace gitlite
