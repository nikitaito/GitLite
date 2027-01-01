#include <catch2/catch_test_macros.hpp>

#include <filesystem>
#include <stdexcept>
#include <string>
#include <vector>

#include "../helpers/TempRepoFixture.h"
#include "gitlite/workdir/WorkDir.h"

namespace fs = std::filesystem;

TEST_CASE("toRepoPath converts relative paths", "[workdir][path]") {
    TempRepoFixture fx;
    fx.write("a.txt", "x");
    fx.write("src/b.txt", "y");
    WorkDir wd(fx.path());
    CwdGuard cwd(fx.path());

    REQUIRE(wd.toRepoPath("a.txt") == "a.txt");
    REQUIRE(wd.toRepoPath("src/b.txt") == "src/b.txt");
    REQUIRE(wd.toRepoPath("./src/b.txt") == "src/b.txt");
    REQUIRE(wd.toRepoPath("src/../a.txt") == "a.txt");
    REQUIRE(wd.toRepoPath("src/") == "src");
}

TEST_CASE("toRepoPath maps the repository root to the empty string", "[workdir][path]") {
    TempRepoFixture fx;
    WorkDir wd(fx.path());
    CwdGuard cwd(fx.path());

    REQUIRE(wd.toRepoPath(".") == "");
    REQUIRE(wd.toRepoPath(fx.path()) == "");
}

TEST_CASE("toRepoPath accepts absolute paths", "[workdir][path]") {
    TempRepoFixture fx;
    fx.write("src/b.txt", "y");
    WorkDir wd(fx.path());

    REQUIRE(wd.toRepoPath(fx.path() / "src" / "b.txt") == "src/b.txt");
}

TEST_CASE("toRepoPath is relative to the current directory", "[workdir][path]") {
    TempRepoFixture fx;
    fx.write("src/b.txt", "y");
    fx.write("c.txt", "z");
    WorkDir wd(fx.path());
    CwdGuard cwd(fx.path() / "src");

    REQUIRE(wd.toRepoPath("b.txt") == "src/b.txt");
    REQUIRE(wd.toRepoPath("../c.txt") == "c.txt");
    REQUIRE(wd.toRepoPath(".") == "src");
}

TEST_CASE("toRepoPath rejects paths outside the repository", "[workdir][path]") {
    TempRepoFixture fx;
    fx.mkdir("repo");
    fx.write("outside.txt", "x");
    WorkDir wd(fx.path() / "repo");
    CwdGuard cwd(fx.path() / "repo");

    REQUIRE_THROWS_AS(wd.toRepoPath("../outside.txt"), std::runtime_error);
    REQUIRE_THROWS_AS(wd.toRepoPath(fx.path() / "outside.txt"), std::runtime_error);
    REQUIRE_THROWS_AS(wd.toRepoPath(".."), std::runtime_error);
    REQUIRE_THROWS_AS(wd.toRepoPath(""), std::runtime_error);
}

TEST_CASE("exists and isDirectory", "[workdir]") {
    TempRepoFixture fx;
    fx.write("a.txt", "x");
    fx.write("src/b.txt", "y");
    WorkDir wd(fx.path());

    REQUIRE(wd.exists("a.txt"));
    REQUIRE(wd.exists("src"));
    REQUIRE_FALSE(wd.exists("missing.txt"));
    REQUIRE_FALSE(wd.isDirectory("a.txt"));
    REQUIRE(wd.isDirectory("src"));
    REQUIRE(wd.isDirectory(""));
}

TEST_CASE("listFiles on a single file returns that file", "[workdir][list]") {
    TempRepoFixture fx;
    fx.write("a.txt", "x");
    WorkDir wd(fx.path());

    REQUIRE(wd.listFiles("a.txt") == std::vector<std::string>{"a.txt"});
}

TEST_CASE("listFiles walks folders recursively in sorted order", "[workdir][list]") {
    TempRepoFixture fx;
    fx.write("z.txt", "1");
    fx.write("src/b.txt", "2");
    fx.write("src/a.txt", "3");
    fx.write("src/deep/c.txt", "4");
    fx.write("docs/readme.md", "5");
    WorkDir wd(fx.path());

    SECTION("whole repository") {
        REQUIRE(wd.listFiles("") == std::vector<std::string>{
            "docs/readme.md", "src/a.txt", "src/b.txt", "src/deep/c.txt", "z.txt"});
    }

    SECTION("one folder") {
        REQUIRE(wd.listFiles("src") == std::vector<std::string>{
            "src/a.txt", "src/b.txt", "src/deep/c.txt"});
    }

    SECTION("missing path gives nothing") {
        REQUIRE(wd.listFiles("nope").empty());
    }
}

TEST_CASE("listFiles ignores .minigit, empty folders and symlinks", "[workdir][list]") {
    TempRepoFixture fx;
    fx.write("a.txt", "x");
    fx.write(".minigit/objects/abc", "secret");
    fx.write(".minigit/HEAD", "ref: refs/heads/main");
    fx.mkdir("empty_dir");
    fx.mkdir("src/empty_inside");
    fx.write("src/b.txt", "y");
    std::error_code ec;
    fs::create_symlink(fx.path() / "a.txt", fx.path() / "link_to_a", ec);
    fs::create_directory_symlink(fx.path() / "src", fx.path() / "link_to_src", ec);
    WorkDir wd(fx.path());

    REQUIRE(wd.listFiles("") == std::vector<std::string>{"a.txt", "src/b.txt"});
    REQUIRE(wd.listFiles(".minigit").empty());
    REQUIRE(wd.listFiles(".minigit/objects").empty());
    REQUIRE(wd.listFiles("empty_dir").empty());

    if (!ec) {
        REQUIRE_FALSE(wd.exists("link_to_a"));
        REQUIRE(wd.listFiles("link_to_a").empty());
    }
}

TEST_CASE("listFiles keeps file names with spaces", "[workdir][list]") {
    TempRepoFixture fx;
    fx.write("my notes/final version.txt", "x");
    WorkDir wd(fx.path());

    REQUIRE(wd.listFiles("") == std::vector<std::string>{"my notes/final version.txt"});
}

TEST_CASE("readFile returns the exact bytes", "[workdir][read]") {
    TempRepoFixture fx;
    const std::string binary("a\0b\r\n\xff", 6);
    fx.write("text.txt", "line1\nline2\n");
    fx.write("bin/data.bin", binary);
    fx.write("empty.txt", "");
    WorkDir wd(fx.path());

    REQUIRE(wd.readFile("text.txt") == "line1\nline2\n");
    REQUIRE(wd.readFile("bin/data.bin") == binary);
    REQUIRE(wd.readFile("empty.txt").empty());
}

TEST_CASE("readFile fails for a missing file", "[workdir][read]") {
    TempRepoFixture fx;
    WorkDir wd(fx.path());

    REQUIRE_THROWS_AS(wd.readFile("missing.txt"), std::runtime_error);
}
