#include <catch2/catch_test_macros.hpp>

#include "gitlite/cli/Args.hpp"
#include "gitlite/cli/CommandDispatcher.hpp"
#include "gitlite/util/GitLiteError.hpp"

TEST_CASE("Args splits the input") {
    Args args = Args::parse({"--order=date", "--force", "main", "--", "a.txt"}, {"--force"}, {"--order"});
    CHECK(args.options["--order"] == "date");
    CHECK(args.flags.count("--force") == 1);
    CHECK(args.positionals == std::vector<std::string>{"main"});
    CHECK(args.paths == std::vector<std::string>{"a.txt"});
}

TEST_CASE("Args reads the next word as a value") {
    Args args = Args::parse({"-m", "first"}, {}, {"-m"});
    CHECK(args.options["-m"] == "first");
}

TEST_CASE("Args rejects bad input") {
    CHECK_THROWS_AS(Args::parse({"--nope"}), GitLiteError);
    CHECK_THROWS_AS(Args::parse({"-m"}, {}, {"-m"}), GitLiteError);
    CHECK_THROWS_AS(Args::parse({"-m", "a", "-m", "b"}, {}, {"-m"}), GitLiteError);
}

TEST_CASE("Dispatcher runs a command") {
    CommandDispatcher dispatcher;
    dispatcher.add("add", [](const std::vector<std::string>&) { return 0; });
    CHECK(dispatcher.run({"add", "a.txt"}) == 0);
}

TEST_CASE("Dispatcher returns an error code") {
    CommandDispatcher dispatcher;
    dispatcher.add("boom", [](const std::vector<std::string>&) -> int {
        throw GitLiteError("broken");
    });
    CHECK(dispatcher.run({}) == 1);
    CHECK(dispatcher.run({"nope"}) == 1);
    CHECK(dispatcher.run({"boom"}) == 1);
}