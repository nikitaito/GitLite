#ifndef STORE_HPP
#define STORE_HPP

#include <filesystem>

#include "gitlite/store/HeadStore.hpp"
#include "gitlite/store/IndexStore.hpp"
#include "gitlite/store/ObjectStore.hpp"
#include "gitlite/store/RefStore.hpp"
#include "gitlite/store/RepoLayout.hpp"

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