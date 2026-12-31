#include <catch2/catch_test_macros.hpp>

#include <sstream>

#include "gitlite/cli/Args.hpp"
#include "gitlite/cli/CommandDispatcher.hpp"
#include "gitlite/util/GitLiteError.hpp"

using namespace gitlite;

TEST_CASE("Args: ParsesFlagsOptionsAndPaths") {
    const Args args = Args::parse({"--order=date", "--force", "main", "--", "-odd.txt"},
                                  {"--force"}, {"--order"});
    CHECK(args.options.at("--order") == "date");
    CHECK(args.flags.count("--force") == 1u);
    CHECK(args.positionals == std::vector<std::string>{"main"});
    CHECK(args.paths == std::vector<std::string>{"-odd.txt"});
}

TEST_CASE("Args: TakesNextTokenAsValue") {
    CHECK(Args::parse({"-m", "-fix"}, {}, {"-m"}).options.at("-m") == "-fix");
}

TEST_CASE("Args: RejectsBadInput") {
    CHECK_THROWS_AS(Args::parse({"--nope"}), GitLiteError);
    CHECK_THROWS_AS(Args::parse({"-m"}, {}, {"-m"}), GitLiteError);
    CHECK_THROWS_AS(Args::parse({"-m", "a", "-m", "b"}, {}, {"-m"}), GitLiteError);
}

TEST_CASE("CommandDispatcher: PassesArgumentsAndExitCode") {
    CommandDispatcher dispatcher;
    std::vector<std::string> seen;
    dispatcher.add("add", [&](const std::vector<std::string>& args) {
        seen = args;
        return 0;
    });
    std::ostringstream err;
    CHECK(dispatcher.run({"add", "a.txt"}, err) == 0);
    CHECK(seen == std::vector<std::string>{"a.txt"});
    CHECK(err.str().empty());
}

TEST_CASE("CommandDispatcher: FailsWithNonZeroExit") {
    CommandDispatcher dispatcher;
    dispatcher.add("boom", [](const std::vector<std::string>&) -> int {
        throw GitLiteError("broken");
    });
    std::ostringstream err;
    CHECK(dispatcher.run({}, err) != 0);
    CHECK(dispatcher.run({"nope"}, err) != 0);
    CHECK(dispatcher.run({"boom"}, err) != 0);
    CHECK(err.str().find("error: broken") != std::string::npos);
}
