#include <catch2/catch_test_macros.hpp>

#include <cstdint>
#include <stdexcept>
#include <string>
#include <vector>

#include "gitlite/objects/Commit.h"

TEST_CASE("Commit stores its fields", "[objects][commit]") {
    Commit c("tree1", {"p1", "p2"}, "alice", 1700000000, "message");

    REQUIRE(c.tree() == "tree1");
    REQUIRE(c.parents().size() == 2);
    REQUIRE(c.parents()[0] == "p1");
    REQUIRE(c.parents()[1] == "p2");
    REQUIRE(c.author() == "alice");
    REQUIRE(c.time() == 1700000000);
    REQUIRE(c.message() == "message");
}

TEST_CASE("Commit serialization format is fixed", "[objects][commit]") {
    SECTION("root commit has no parent line") {
        Commit c("t1", {}, "alice", 100, "first");
        REQUIRE(c.serialize() ==
                "tree t1\n"
                "author alice\n"
                "time 100\n"
                "\n"
                "first");
    }

    SECTION("one parent") {
        Commit c("t2", {"c1"}, "alice", 200, "second");
        REQUIRE(c.serialize() ==
                "tree t2\n"
                "parent c1\n"
                "author alice\n"
                "time 200\n"
                "\n"
                "second");
    }

    SECTION("merge commit has two parent lines in order") {
        Commit c("t3", {"c2", "d2"}, "alice", 300, "merge");
        REQUIRE(c.serialize() ==
                "tree t3\n"
                "parent c2\n"
                "parent d2\n"
                "author alice\n"
                "time 300\n"
                "\n"
                "merge");
    }
}

TEST_CASE("Commit serialization is deterministic", "[objects][commit]") {
    Commit a("t", {"p"}, "alice", 5, "m");
    Commit b("t", {"p"}, "alice", 5, "m");
    REQUIRE(a.serialize() == b.serialize());
}

TEST_CASE("Commit round trip keeps every field", "[objects][commit]") {
    SECTION("root commit") {
        Commit restored = Commit::deserialize(Commit("t1", {}, "alice", 100, "first").serialize());
        REQUIRE(restored.tree() == "t1");
        REQUIRE(restored.parents().empty());
        REQUIRE(restored.author() == "alice");
        REQUIRE(restored.time() == 100);
        REQUIRE(restored.message() == "first");
    }

    SECTION("merge commit keeps parent order") {
        Commit restored =
            Commit::deserialize(Commit("t", {"second", "first"}, "bob", 7, "merge").serialize());
        REQUIRE(restored.parents().size() == 2);
        REQUIRE(restored.parents()[0] == "second");
        REQUIRE(restored.parents()[1] == "first");
    }

    SECTION("author with spaces") {
        Commit restored = Commit::deserialize(Commit("t", {}, "Alice Smith", 1, "m").serialize());
        REQUIRE(restored.author() == "Alice Smith");
    }

    SECTION("time boundaries") {
        for (std::int64_t t : {std::int64_t{0}, std::int64_t{1}, std::int64_t{4102444800},
                               std::int64_t{9223372036854775807}}) {
            Commit restored = Commit::deserialize(Commit("t", {}, "a", t, "m").serialize());
            REQUIRE(restored.time() == t);
        }
    }
}

TEST_CASE("Commit message is preserved exactly", "[objects][commit]") {
    auto roundTrip = [](const std::string& msg) {
        return Commit::deserialize(Commit("t", {"p"}, "a", 1, msg).serialize()).message();
    };

    SECTION("empty message") {
        REQUIRE(roundTrip("").empty());
    }

    SECTION("multi-line message") {
        REQUIRE(roundTrip("subject\n\nbody line 1\nbody line 2") ==
                "subject\n\nbody line 1\nbody line 2");
    }

    SECTION("message that looks like a header") {
        REQUIRE(roundTrip("tree fake\nparent fake") == "tree fake\nparent fake");
    }

    SECTION("leading and trailing newlines") {
        REQUIRE(roundTrip("\nstart") == "\nstart");
        REQUIRE(roundTrip("end\n") == "end\n");
    }
}

TEST_CASE("Commit rejects an author containing a newline", "[objects][commit]") {
    REQUIRE_THROWS_AS(Commit("t", {}, "a\nb", 1, "m"), std::runtime_error);
}

TEST_CASE("Commit::deserialize rejects corrupt input", "[objects][commit]") {
    SECTION("no blank line between header and message") {
        REQUIRE_THROWS_AS(Commit::deserialize("tree t\nauthor a\ntime 1"), std::runtime_error);
    }

    SECTION("unknown header key") {
        REQUIRE_THROWS_AS(Commit::deserialize("tree t\ncolor red\nauthor a\ntime 1\n\nm"),
                          std::runtime_error);
    }

    SECTION("header line without a value separator") {
        REQUIRE_THROWS_AS(Commit::deserialize("tree\nauthor a\ntime 1\n\nm"), std::runtime_error);
    }

    SECTION("time is not a number") {
        REQUIRE_THROWS(Commit::deserialize("tree t\nauthor a\ntime abc\n\nm"));
    }
}
