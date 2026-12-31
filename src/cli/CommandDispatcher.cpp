#include "gitlite/cli/CommandDispatcher.hpp"

#include <iostream>

#include "gitlite/util/GitLiteError.hpp"

void CommandDispatcher::add(const std::string& name, const Handler& handler) {
    handlers[name] = handler;
}

int CommandDispatcher::run(const std::vector<std::string>& input) const {
    if (input.empty()) {
        std::cerr << "usage: gitlite <command> [args]\n";
        return 1;
    }

    auto found = handlers.find(input[0]);
    if (found == handlers.end()) {
        std::cerr << "error: unknown command: " << input[0] << "\n";
        return 1;
    }

    try {
        std::vector<std::string> args(input.begin() + 1, input.end());
        return found->second(args);
    } catch (const GitLiteError& error) {
        std::cerr << "error: " << error.what() << "\n";
        return 1;
    } catch (const std::exception& error) {
        std::cerr << "fatal: " << error.what() << "\n";
        return 2;
    }
}