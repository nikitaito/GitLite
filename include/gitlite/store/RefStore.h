#ifndef REF_STORE_H
#define REF_STORE_H

#include <filesystem>
#include <string>
#include <vector>

class RefStore {
public:
    explicit RefStore(const std::filesystem::path&);

    bool exists(const std::string&) const;
    std::string read(const std::string&) const;
    void write(const std::string&, const std::string&) const;
    std::vector<std::string> list() const;

private:
    std::filesystem::path directory;
};

#endif