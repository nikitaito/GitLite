#include <catch2/catch_test_macros.hpp>

#include <filesystem>

#include "gitlite/store/RepoLocator.hpp"
#include "gitlite/util/GitLiteError.hpp"

static std::filesystem::path emptyFolder(const std::string& name) {
    std::filesystem::path path = std::filesystem::temp_directory_path() / ("gitlite_" + name);
    std::filesystem::remove_all(path);
    std::filesystem::create_directories(path);
    return path;
}

TEST_CASE("init creates a repository once") {
    auto root = emptyFolder("init");
    Store::init(root);

    Store store = RepoLocator::open(root);
    CHECK(store.head.read().attached);
    CHECK(store.head.read().target == "main");
    CHECK_FALSE(store.refs.exists("main"));
    CHECK_THROWS_AS(Store::init(root), GitLiteError);
}

TEST_CASE("open fails outside a repository") {
    CHECK_THROWS_AS(RepoLocator::open(emptyFolder("outside")), GitLiteError);
}

TEST_CASE("same content is stored once") {
    auto root = emptyFolder("objects");
    Store::init(root);
    Store store(root);

    std::string first = store.objects.write("hello\n");
    std::string second = store.objects.write("hello\n");
    CHECK(first == second);
    CHECK(store.objects.read(first) == "hello\n");
}

TEST_CASE("refs, head and index can be saved and loaded") {
    auto root = emptyFolder("state");
    Store::init(root);
    Store store(root);

    store.refs.write("main", "abc");
    store.refs.write("main", "def");
    CHECK(store.refs.read("main") == "def");
    CHECK(store.refs.list() == std::vector<std::string>{"main"});

    store.head.write({false, "def"});
    CHECK_FALSE(store.head.read().attached);
    CHECK(store.head.read().target == "def");

    store.index.save({{"src/my file.txt", {"abc", 5, 100}}});
    Index index = store.index.load();
    CHECK(index.at("src/my file.txt").hash == "abc");
    CHECK(index.at("src/my file.txt").size == 5);
    CHECK(index.at("src/my file.txt").mtime == 100);
}