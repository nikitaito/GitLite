#ifndef WORKDIR_H
#define WORKDIR_H

#include <filesystem>
#include <string>
#include <vector>

namespace fs = std::filesystem ;

class WorkDir {
    private:
        fs::path root_;
        fs::path absolute(const std::string& repoPath) const;

    public:
        explicit WorkDir(const fs::path& root);
        const fs::path& root() const;
        std::string toRepoPath(const fs::path& input) const;
        bool exists(const std::string& repoPath) const;
        bool isDirectory(const std::string& repoPath) const;
        std::vector<std::string> listFiles(const std::string& repoPath) const;
        std::string readFile(const std::string& repoPath) const;
};

#endif // WORKDIR_H
