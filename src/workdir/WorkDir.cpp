#include "gitlite/workdir/WorkDir.h"

#include <algorithm>
#include <fstream>
#include <iterator>
#include <stdexcept>

using namespace std;
namespace fs = filesystem;


const char* const kInternalDir = ".gitlite";

bool isRegularFile(const fs::path& p) {
    error_code ec;
    const fs::file_status st = fs::symlink_status(p, ec);
    return !ec && fs::is_regular_file(st);
}

bool isRealDirectory(const fs::path& p) {
    error_code ec;
    const fs::file_status st = fs::symlink_status(p, ec);
    return !ec && fs::is_directory(st);
}

WorkDir::WorkDir(const fs::path& root) : root_(fs::weakly_canonical(fs::absolute(root))) {}

const fs::path& WorkDir::root() const {
    return root_;
}

fs::path WorkDir::absolute(const string& repoPath) const {
    return repoPath.empty() ? root_ : root_ / repoPath;
}

string WorkDir::toRepoPath(const fs::path& input) const {
    if (input.empty())
        throw runtime_error("empty path");

    fs::path p = fs::absolute(input).lexically_normal();
    if (!p.has_filename())
        p = p.parent_path();   

    if (p.has_parent_path())
        p = fs::weakly_canonical(p.parent_path()) / p.filename();

    const fs::path rel = p.lexically_relative(root_);
    if (rel.empty() || *rel.begin() == "..")
        throw runtime_error("path is outside the repository: " + input.string());

    return rel == "." ? string() : rel.generic_string();
}

bool WorkDir::exists(const string& repoPath) const {
    const fs::path p = absolute(repoPath);
    return isRegularFile(p) || isRealDirectory(p);
}

bool WorkDir::isDirectory(const string& repoPath) const {
    return isRealDirectory(absolute(repoPath));
}

vector<string> WorkDir::listFiles(const string& repoPath) const {
    vector<string> result;

    const fs::path first = fs::path(repoPath).empty() ? fs::path() : *fs::path(repoPath).begin();
    if (first == kInternalDir)
        return result;

    const fs::path start = absolute(repoPath);

    if (isRegularFile(start)) {
        result.push_back(repoPath);
        return result;
    }
    if (!isRealDirectory(start))
        return result;

    fs::recursive_directory_iterator it(start), end;
    for (; it != end; ++it) {
        const fs::path& p = it->path();

        if (p.filename() == kInternalDir && p.parent_path() == root_) {
            it.disable_recursion_pending();
            continue;
        }
        if (it->is_symlink())
            continue;
        if (!isRegularFile(p))
            continue;

        result.push_back(p.lexically_relative(root_).generic_string());
    }

    sort(result.begin(), result.end());
    return result;
}

string WorkDir::readFile(const string& repoPath) const {
    ifstream in(absolute(repoPath), ios::binary);
    if (!in)
        throw runtime_error("cannot read file: " + repoPath);

    return string(istreambuf_iterator<char>(in), istreambuf_iterator<char>());
}