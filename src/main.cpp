#include <string>
#include <vector>

#include "gitlite/cli/CommandDispatcher.hpp"
#include "gitlite/util/GitLiteError.hpp"

int main(int argc, char* argv[]) {
    CommandDispatcher dispatcher;

    const std::vector<std::string> commands = {
        "init", "add", "commit", "status", "diff", "branch", "checkout",
        "log", "merge", "cherry-pick", "revert", "rebase", "stash", "bisect"};

    for (const std::string& name : commands) {
        dispatcher.add(name, [name](const std::vector<std::string>&) -> int {
            throw GitLiteError(name + ": not implemented yet");
        });
    }

    std::vector<std::string> input(argv + 1, argv + argc);
    return dispatcher.run(input);
}