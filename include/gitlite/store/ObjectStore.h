#ifndef OBJECT_STORE_H
#define OBJECT_STORE_H

#include <filesystem>
#include <string>

class ObjectStore {
public:
    explicit ObjectStore(const std::filesystem::path&);

    std::string write(const std::string&) const;
    std::string read(const std::string&) const;
    bool exists(const std::string&) const;

private:
    std::filesystem::path directory;
};

#endif