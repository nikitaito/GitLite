#include "gitlite/store/IndexStore.hpp"

#include <sstream>

#include "gitlite/util/FileIO.hpp"
#include "gitlite/util/GitLiteError.hpp"

IndexStore::IndexStore(const std::filesystem::path& path) : file(path) {}

Index IndexStore::load() const {
    Index index;
    if (!std::filesystem::exists(file)) {
        return index;
    }

    std::istringstream lines(FileIO::read(file));
    std::string line;
    while (std::getline(lines, line)) {
        std::istringstream fields(line);
        IndexEntry entry;
        std::string path;

        fields >> entry.hash >> entry.size >> entry.mtime;
        fields.get();
        if (!std::getline(fields, path)) {
            throw GitLiteError("corrupt index file");
        }
        index[path] = entry;
    }
    return index;
}

void IndexStore::save(const Index& index) const {
    std::ostringstream text;
    for (const auto& [path, entry] : index) {
        text << entry.hash << ' ' << entry.size << ' ' << entry.mtime << ' ' << path << '\n';
    }
    FileIO::write(file, text.str());
}