#include "gitlite/store/Store.hpp"

#include "gitlite/util/GitLiteError.hpp"

Store::Store(const std::filesystem::path& root)
    : layout(root),
      objects(layout.objectsDir()),
      refs(layout.headsDir()),
      head(layout.headFile()),
      index(layout.indexFile()) {}

void Store::init(const std::filesystem::path& root) {
    Store store(root);
    if (std::filesystem::exists(store.layout.gitDir())) {
        throw GitLiteError("repository already exists");
    }

    std::filesystem::create_directories(store.layout.objectsDir());
    std::filesystem::create_directories(store.layout.headsDir());
    store.head.write({true, "main"});
}