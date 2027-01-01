#include <string>
#include <vector>

#include "gitlite/cli/CommandDispatcher.hpp"
#include "gitlite/cli/InitCommand.hpp"
#include "gitlite/util/GitLiteError.hpp"

static int notImplemented(const std::vector<std::string>&) {
    throw GitLiteError("command not implemented yet");
}

int main(int argc, char* argv[]) {
    CommandDispatcher dispatcher;

    const std::vector<std::string> commands = {
        "add", "commit", "status", "diff", "branch", "checkout",
        "log", "merge", "cherry-pick", "revert", "rebase", "stash", "bisect"};

    for (const std::string& name : commands) {
        dispatcher.add(name, notImplemented);
    }

    dispatcher.add("init", InitCommand::run);

    std::vector<std::string> input(argv + 1, argv + argc);
    return dispatcher.run(input);
}