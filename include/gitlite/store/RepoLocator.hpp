#ifndef REPO_LOCATOR_HPP
#define REPO_LOCATOR_HPP

#include <filesystem>

#include "gitlite/store/Store.hpp"

class RepoLocator {
public:
    static Store open(const std::filesystem::path&);
};

#endif