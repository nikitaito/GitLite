#include <iostream>
#include <string>
#include <vector>

#include "gitlite/cli/CommandDispatcher.hpp"
#include "gitlite/util/GitLiteError.hpp"

int main(int argc, char** argv) {
    gitlite::CommandDispatcher dispatcher;

    // Placeholders: each one is replaced when its command is implemented.
    for (const char* name : {"init", "add", "commit", "status", "diff", "branch", "checkout",
                             "log", "merge", "cherry-pick", "revert", "rebase", "stash",
                             "bisect"}) {
        dispatcher.add(name, [name](const std::vector<std::string>&) -> int {
            throw gitlite::GitLiteError(std::string(name) + ": not implemented yet");
        });
    }

    return dispatcher.run({argv + (argc > 0 ? 1 : 0), argv + argc}, std::cerr);
}
