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

