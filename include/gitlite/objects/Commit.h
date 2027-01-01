#ifndef COMMIT_H
#define COMMIT_H

#include <cstdint>
#include <string>
#include <vector>


class Commit {
    private:
        std::string tree_;
        std::vector<std::string> parents_;
        std::string author_;
        std::int64_t time_;
        std::string message_;

    public:
        Commit(std::string tree, std::vector<std::string> parents, std::string author, std::int64_t time, std::string message);

        const std::string& tree() const;
        const std::vector<std::string>& parents() const;
        const std::string& author() const;
        std::int64_t time() const;
        const std::string& message() const;

        std::string serialize() const;
        static Commit deserialize(const std::string& raw);

};


#endif // COMMIT_H



