#ifndef INDEX_STORE_HPP
#define INDEX_STORE_HPP

#include <filesystem>
#include <map>
#include <string>

struct IndexEntry {
    std::string hash;
    long long size;
    long long mtime;
};

using Index = std::map<std::string, IndexEntry>;

class IndexStore {
public:
    explicit IndexStore(const std::filesystem::path&);

    Index load() const;
    void save(const Index&) const;

private:
    std::filesystem::path file;
};

#endif