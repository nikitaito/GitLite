#ifndef REPO_LAYOUT_HPP
#define REPO_LAYOUT_HPP

#include <filesystem>

class RepoLayout {
public:
    explicit RepoLayout(const std::filesystem::path&);

    std::filesystem::path gitDir() const;
    std::filesystem::path objectsDir() const;
    std::filesystem::path headsDir() const;
    std::filesystem::path headFile() const;
    std::filesystem::path indexFile() const;

private:
    std::filesystem::path root;
};

#endif