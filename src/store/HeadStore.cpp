
#include "gitlite/store/HeadStore.hpp"

#include "gitlite/util/FileIO.hpp"

static const std::string prefix = "ref: refs/heads/";

HeadStore::HeadStore(const std::filesystem::path& path) : file(path) {}

Head HeadStore::read() const {
    std::string text = FileIO::read(file);
    text = text.substr(0, text.find('\n'));

    if (text.rfind(prefix, 0) == 0) {
        return {true, text.substr(prefix.size())};
    }
    return {false, text};
}

void HeadStore::write(const Head& head) const {
    std::string text = head.attached ? prefix + head.target : head.target;
    FileIO::write(file, text + "\n");
}