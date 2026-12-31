#include <catch2/catch_test_macros.hpp>

#include <cstdlib>

#include "gitlite/util/Env.hpp"
#include "gitlite/util/GitLiteError.hpp"
#include "gitlite/util/Sha.hpp"

static void setVariable(const char* name, const char* value) {
#ifdef _WIN32
    _putenv_s(name, value);
#else
    setenv(name, value, 1);
#endif
}

static void clearVariables() {
#ifdef _WIN32
    _putenv_s("MINIGIT_TIMESTAMP", "");
    _putenv_s("MINIGIT_AUTHOR", "");
#else
    unsetenv("MINIGIT_TIMESTAMP");
    unsetenv("MINIGIT_AUTHOR");
#endif
}

TEST_CASE("Sha gives known hashes") {
    CHECK(Sha::hex("") == "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855");
    CHECK(Sha::hex("abc") == "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad");
}

TEST_CASE("Env reads variables") {
    setVariable("MINIGIT_TIMESTAMP", "1700000000");
    setVariable("MINIGIT_AUTHOR", "yousef");
    CHECK(Env::timestamp() == 1700000000);
    CHECK(Env::author() == "yousef");
    clearVariables();
}

TEST_CASE("Env has default values") {
    clearVariables();
    CHECK(Env::timestamp() > 0);
    CHECK(Env::author() == "unknown");
}

TEST_CASE("Env rejects bad values") {
    setVariable("MINIGIT_TIMESTAMP", "12x");
    CHECK_THROWS_AS(Env::timestamp(), GitLiteError);
    setVariable("MINIGIT_AUTHOR", "a\nb");
    CHECK_THROWS_AS(Env::author(), GitLiteError);
    clearVariables();
}