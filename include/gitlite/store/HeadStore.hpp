#ifndef HEAD_STORE_HPP
#define HEAD_STORE_HPP

#include <filesystem>
#include <string>

struct Head {
    bool attached;
    std::string target;
};

class HeadStore {
public:
    explicit HeadStore(const std::filesystem::path&);

    Head read() const;
    void write(const Head&) const;

private:
    std::filesystem::path file;
};

#endif