
#include "gitlite/store/RefStore.hpp"

#include <algorithm>

#include "gitlite/util/FileIO.hpp"

RefStore::RefStore(const std::filesystem::path& path) : directory(path) {}

bool RefStore::exists(const std::string& name) const {
    return std::filesystem::is_regular_file(directory / name);
}

std::string RefStore::read(const std::string& name) const {
    std::string text = FileIO::read(directory / name);
    return text.substr(0, text.find('\n'));
}

void RefStore::write(const std::string& name, const std::string& hash) const {
    FileIO::write(directory / name, hash + "\n");
}

std::vector<std::string> RefStore::list() const {
    std::vector<std::string> names;
    for (const auto& entry : std::filesystem::recursive_directory_iterator(directory)) {
        if (entry.is_regular_file()) {
            names.push_back(entry.path().lexically_relative(directory).generic_string());
        }
    }
    std::sort(names.begin(), names.end());
    return names;
}