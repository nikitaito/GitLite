#include "gitlite/util/FileIO.hpp"

#include <fstream>
#include <iterator>
#include <system_error>

#include "gitlite/util/GitLiteError.hpp"

std::string FileIO::read(const std::filesystem::path& path) {
    std::ifstream file(path, std::ios::binary);
    if (!file) {
        throw GitLiteError("cannot read file: " + path.string());
    }
    return std::string(std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>());
}

void FileIO::write(const std::filesystem::path& path, const std::string& data) {
    if (path.has_parent_path()) {
        std::filesystem::create_directories(path.parent_path());
    }

    std::filesystem::path temp = path;
    temp += ".tmp";

    std::ofstream file(temp, std::ios::binary);
    file << data;
    file.close();
    if (!file) {
        throw GitLiteError("cannot write file: " + path.string());
    }

    std::error_code error;
    std::filesystem::rename(temp, path, error);
    if (error) {
        std::filesystem::remove(path);
        std::filesystem::rename(temp, path);
    }
}