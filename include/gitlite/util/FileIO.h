#ifndef FILE_IO_H
#define FILE_IO_H

#include <filesystem>
#include <string>

class FileIO {
public:
    static std::string read(const std::filesystem::path&);
    static void write(const std::filesystem::path&, const std::string&);
};

#endif