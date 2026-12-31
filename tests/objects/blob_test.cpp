#include <catch2/catch_test_macros.hpp>

#include <string>

#include "gitlite/objects/Blob.h"

TEST_CASE("Blob keeps its data unchanged", "[objects][blob]") {
    Blob b("hello");
    REQUIRE(b.data() == "hello");
    REQUIRE(b.serialize() == "hello");
}

TEST_CASE("Blob can be empty", "[objects][blob]") {
    Blob b("");
    REQUIRE(b.data().empty());
    REQUIRE(b.serialize().empty());
    REQUIRE(Blob::deserialize("").data().empty());
}

TEST_CASE("Blob round trip is lossless", "[objects][blob]") {
    SECTION("text with newlines and spaces") {
        const std::string raw = "line1\nline2\n\n  indented\n";
        REQUIRE(Blob::deserialize(Blob(raw).serialize()).data() == raw);
    }

    SECTION("binary data with embedded NUL bytes") {
        const std::string raw("a\0b\0\xff\x01", 6);
        Blob restored = Blob::deserialize(Blob(raw).serialize());
        REQUIRE(restored.data().size() == 6);
        REQUIRE(restored.data() == raw);
    }
}
