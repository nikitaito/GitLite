#include "gitlite/cli/InitCommand.hpp"

#include <iostream>

#include "gitlite/store/Store.hpp"
#include "gitlite/util/GitLiteError.h"

int InitCommand::run(const std::vector<std::string>& args) {
    if (!args.empty()) {
        throw GitLiteError("usage: gitlite init");
    }

    Store::init(std::filesystem::current_path());
    std::cout << "Initialized empty repository in .minigit\n";
    return 0;
}