#ifndef FILE_IO_HPP
#define FILE_IO_HPP

#include <filesystem>
#include <string>

class FileIO {
public:
    static std::string read(const std::filesystem::path&);
    static void write(const std::filesystem::path&, const std::string&);
};

#endif