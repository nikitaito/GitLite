#include <catch2/catch_test_macros.hpp>

#include <cstdlib>

#include "gitlite/util/Env.hpp"
#include "gitlite/util/GitLiteError.hpp"
#include "gitlite/util/Sha.hpp"

using namespace gitlite;

namespace {
// Portable replacements for POSIX setenv/unsetenv (missing on Windows).
void setVar(const char* name, const char* value) {
#ifdef _WIN32
    _putenv_s(name, value);  // an empty value removes the variable
#else
    setenv(name, value, 1);
#endif
}
void unsetVar(const char* name) {
#ifdef _WIN32
    _putenv_s(name, "");
#else
    unsetenv(name);
#endif
}
}  // namespace

TEST_CASE("Sha: MatchesKnownVectors") {
    CHECK(Sha::hex("") == "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855");
    CHECK(Sha::hex("abc") == "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad");
}

TEST_CASE("Env: ReadsInjectedValues") {
    setVar("MINIGIT_TIMESTAMP", "1700000000");
    setVar("MINIGIT_AUTHOR", "yousef");
    CHECK(Env::timestamp() == 1700000000);
    CHECK(Env::author() == "yousef");
    unsetVar("MINIGIT_TIMESTAMP");
    unsetVar("MINIGIT_AUTHOR");
}

TEST_CASE("Env: UsesDefaultsWhenUnset") {
    unsetVar("MINIGIT_TIMESTAMP");
    unsetVar("MINIGIT_AUTHOR");
    CHECK(Env::timestamp() > 0);
    CHECK(Env::author() == "unknown");
}

TEST_CASE("Env: RejectsInvalidValues") {
    for (const char* bad : {"abc", "12x", "-5", "99999999999999999999"}) {
        setVar("MINIGIT_TIMESTAMP", bad);
        INFO(bad);
        CHECK_THROWS_AS(Env::timestamp(), GitLiteError);
    }
    setVar("MINIGIT_AUTHOR", "a\nb");
    CHECK_THROWS_AS(Env::author(), GitLiteError);
    unsetVar("MINIGIT_TIMESTAMP");
    unsetVar("MINIGIT_AUTHOR");
}
