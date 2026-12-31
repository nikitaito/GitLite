#include <catch2/catch_test_macros.hpp>

#include <stdexcept>
#include <string>
#include <vector>

#include "gitlite/objects/Tree.h"

namespace {

Entry blob(const std::string& name, const std::string& hash) {
    return Entry(name, ObjectType::Blob, hash);
}

Entry tree(const std::string& name, const std::string& hash) {
    return Entry(name, ObjectType::Tree, hash);
}

}  // namespace

TEST_CASE("Empty Tree serializes to an empty string", "[objects][tree]") {
    Tree t;
    REQUIRE(t.entries().empty());
    REQUIRE(t.serialize().empty());
    REQUIRE(Tree::deserialize("").entries().empty());
}

TEST_CASE("Tree sorts its entries by name", "[objects][tree]") {
    Tree t({blob("c.txt", "h3"), tree("src", "h4"), blob("a.txt", "h1"), blob("b.txt", "h2")});

    REQUIRE(t.entries().size() == 4);
    REQUIRE(t.entries()[0].name() == "a.txt");
    REQUIRE(t.entries()[1].name() == "b.txt");
    REQUIRE(t.entries()[2].name() == "c.txt");
    REQUIRE(t.entries()[3].name() == "src");
}

TEST_CASE("Tree serialization format is fixed", "[objects][tree]") {
    Tree t({tree("src", "h2"), blob("a.txt", "h1")});
    REQUIRE(t.serialize() == "blob h1 a.txt\ntree h2 src\n");
}

TEST_CASE("Input order does not change the serialization", "[objects][tree]") {
    // Same content must always give the same bytes, otherwise the hash changes.
    Tree one({blob("a", "h1"), blob("b", "h2"), tree("c", "h3")});
    Tree two({tree("c", "h3"), blob("b", "h2"), blob("a", "h1")});
    Tree three({blob("b", "h2"), tree("c", "h3"), blob("a", "h1")});

    REQUIRE(one.serialize() == two.serialize());
    REQUIRE(one.serialize() == three.serialize());
}

TEST_CASE("Tree round trip keeps names, types and hashes", "[objects][tree]") {
    Tree original({blob("a.txt", "h1"), tree("docs", "h2"), blob("z.md", "h3")});
    Tree restored = Tree::deserialize(original.serialize());

    REQUIRE(restored.entries().size() == 3);
    for (std::size_t i = 0; i < 3; ++i) {
        REQUIRE(restored.entries()[i].name() == original.entries()[i].name());
        REQUIRE(restored.entries()[i].type() == original.entries()[i].type());
        REQUIRE(restored.entries()[i].hash() == original.entries()[i].hash());
    }
    REQUIRE(restored.serialize() == original.serialize());
}

TEST_CASE("Tree round trip works for names with spaces", "[objects][tree]") {
    Tree original({blob("my file.txt", "h1"), blob("a  b", "h2")});
    Tree restored = Tree::deserialize(original.serialize());

    REQUIRE(restored.entries().size() == 2);
    REQUIRE(restored.entries()[0].name() == "a  b");
    REQUIRE(restored.entries()[1].name() == "my file.txt");
}

TEST_CASE("Tree::deserialize rejects corrupt input", "[objects][tree]") {
    SECTION("unknown object type") {
        REQUIRE_THROWS_AS(Tree::deserialize("file h1 a.txt\n"), std::runtime_error);
    }

    SECTION("a commit entry is not allowed inside a tree") {
        REQUIRE_THROWS_AS(Tree::deserialize("commit h1 a.txt\n"), std::runtime_error);
    }

    SECTION("missing name field") {
        REQUIRE_THROWS_AS(Tree::deserialize("blob h1\n"), std::runtime_error);
    }

    SECTION("only one field") {
        REQUIRE_THROWS_AS(Tree::deserialize("blob\n"), std::runtime_error);
    }

    SECTION("blank line") {
        REQUIRE_THROWS_AS(Tree::deserialize("blob h1 a.txt\n\ntree h2 src\n"), std::runtime_error);
    }
}
