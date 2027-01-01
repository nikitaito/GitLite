#include "gitlite/store/ObjectStore.hpp"

#include "gitlite/util/FileIO.hpp"
#include "gitlite/util/Sha.hpp"

ObjectStore::ObjectStore(const std::filesystem::path& path) : directory(path) {}

std::string ObjectStore::write(const std::string& data) const {
    std::string hash = Sha::hex(data);
    if (!exists(hash)) {
        FileIO::write(directory / hash, data);
    }
    return hash;
}

std::string ObjectStore::read(const std::string& hash) const {
    return FileIO::read(directory / hash);
}

bool ObjectStore::exists(const std::string& hash) const {
    return std::filesystem::is_regular_file(directory / hash);
}