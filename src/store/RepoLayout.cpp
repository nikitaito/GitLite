#include "gitlite/store/RepoLayout.hpp"

RepoLayout::RepoLayout(const std::filesystem::path& rootPath) : root(rootPath) {}

std::filesystem::path RepoLayout::gitDir() const {
    return root / ".minigit";
}

std::filesystem::path RepoLayout::objectsDir() const {
    return gitDir() / "objects";
}

std::filesystem::path RepoLayout::headsDir() const {
    return gitDir() / "refs" / "heads";
}

std::filesystem::path RepoLayout::headFile() const {
    return gitDir() / "HEAD";
}

std::filesystem::path RepoLayout::indexFile() const {
    return gitDir() / "index";
}