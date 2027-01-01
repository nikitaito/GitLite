#include "gitlite/store/RepoLocator.h"

#include "gitlite/util/GitLiteError.h"

Store RepoLocator::open(const std::filesystem::path& root) {
    Store store(root);
    if (!std::filesystem::is_directory(store.layout.gitDir())) {
        throw GitLiteError("not a gitlite repository");
    }
    return store;
}