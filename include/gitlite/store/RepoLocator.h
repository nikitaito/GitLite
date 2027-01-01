#ifndef REPO_LOCATOR_H
#define REPO_LOCATOR_H

#include <filesystem>

#include "gitlite/store/Store.h"

class RepoLocator {
public:
    static Store open(const std::filesystem::path&);
};

#endif