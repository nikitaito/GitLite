#include <catch2/catch_test_macros.hpp>

#include <stdexcept>

#include "gitlite/objects/Entry.h"

TEST_CASE("Entry stores its fields", "[objects][entry]") {
    Entry e("a.txt", ObjectType::Blob, "abc123");
    REQUIRE(e.name() == "a.txt");
    REQUIRE(e.type() == ObjectType::Blob);
    REQUIRE(e.hash() == "abc123");

    Entry dir("src", ObjectType::Tree, "def456");
    REQUIRE(dir.type() == ObjectType::Tree);
}

TEST_CASE("Entry accepts file names with spaces", "[objects][entry]") {
    REQUIRE_NOTHROW(Entry("my file.txt", ObjectType::Blob, "abc"));
}

TEST_CASE("Entry rejects invalid names", "[objects][entry]") {
    SECTION("empty name") {
        REQUIRE_THROWS_AS(Entry("", ObjectType::Blob, "abc"), std::runtime_error);
    }

    SECTION("name containing a newline") {
        REQUIRE_THROWS_AS(Entry("a\nb", ObjectType::Blob, "abc"), std::runtime_error);
    }
}

TEST_CASE("Entry rejects the Commit type", "[objects][entry]") {
    REQUIRE_THROWS_AS(Entry("x", ObjectType::Commit, "abc"), std::runtime_error);
}
