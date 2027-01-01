#ifndef GITLITE_TESTS_TEMPREPOFIXTURE_H
#define GITLITE_TESTS_TEMPREPOFIXTURE_H

#include <filesystem>
#include <fstream>
#include <random>
#include <string>

// Creates a unique temporary directory for one test and removes it afterwards.
class TempRepoFixture {
    private:
        std::filesystem::path path_;

    public:
        TempRepoFixture() {
            std::random_device rd;
            std::mt19937_64 gen(rd());
            path_ = std::filesystem::temp_directory_path() / ("gitlite_test_" + std::to_string(gen()));
            std::filesystem::create_directories(path_);
        }

        ~TempRepoFixture() {
            std::error_code ec;
            std::filesystem::remove_all(path_, ec);
        }

        TempRepoFixture(const TempRepoFixture&) = delete;
        TempRepoFixture& operator=(const TempRepoFixture&) = delete;

        const std::filesystem::path& path() const { return path_; }

        // Writes a file (creating parent folders) relative to the fixture root
        void write(const std::string& relPath, const std::string& content) const {
            const std::filesystem::path p = path_ / relPath;
            std::filesystem::create_directories(p.parent_path());
            std::ofstream out(p, std::ios::binary);
            out << content;
        }

        void mkdir(const std::string& relPath) const {
            std::filesystem::create_directories(path_ / relPath);
        }
};

// Changes the current directory for the lifetime of the object
class CwdGuard {
    private:
        std::filesystem::path saved_;

    public:
        explicit CwdGuard(const std::filesystem::path& dir) : saved_(std::filesystem::current_path()) {
            std::filesystem::current_path(dir);
        }
        ~CwdGuard() {
            std::error_code ec;
            std::filesystem::current_path(saved_, ec);
        }
        CwdGuard(const CwdGuard&) = delete;
        CwdGuard& operator=(const CwdGuard&) = delete;
};

#endif // GITLITE_TESTS_TEMPREPOFIXTURE_H
