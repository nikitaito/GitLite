#ifndef STORE_H
#define STORE_H

#include <filesystem>

#include "gitlite/store/HeadStore.h"
#include "gitlite/store/IndexStore.h"
#include "gitlite/store/ObjectStore.h"
#include "gitlite/store/RefStore.h"
#include "gitlite/store/RepoLayout.h"

class Store {
public:
    explicit Store(const std::filesystem::path&);

    static void init(const std::filesystem::path&);

    RepoLayout layout;
    ObjectStore objects;
    RefStore refs;
    HeadStore head;
    IndexStore index;
};

#endif