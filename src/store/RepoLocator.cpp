#include "gitlite/store/RepoLocator.hpp"

#include "gitlite/util/GitLiteError.hpp"

Store RepoLocator::open(const std::filesystem::path& root) {
    Store store(root);
    if (!std::filesystem::is_directory(store.layout.gitDir())) {
        throw GitLiteError("not a gitlite repository");
    }
    return store;
}