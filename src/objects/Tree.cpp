#include "gitlite/objects/Tree.h"

#include <algorithm>
#include <sstream>
#include <stdexcept>
#include <utility>

using namespace std;

Tree::Tree(std::vector<Entry> entries) : entries_(std::move(entries)) {
    sort(entries_.begin(), entries_.end(),
              [](const Entry& a, const Entry& b) { return a.name() < b.name(); });
}

const vector<Entry>& Tree::entries() const { 
    return entries_; 
}

string Tree::serialize() const {
    string out;
    for (const Entry& e : entries_) {
        out += e.type() == ObjectType::Tree ? "tree " : "blob ";
        out += e.hash() + " " + e.name() + "\n";
    }
    return out;
}

Tree Tree::deserialize(const string& raw) {
    vector<Entry> entries;
    istringstream in(raw);
    string line;
    while (getline(in, line)) {
        const auto first = line.find(' ');
        const auto second = line.find(' ', first + 1);
        if (first == string::npos || second == string::npos)
            throw runtime_error("corrupt tree object");

        const string type = line.substr(0, first);
        if (type != "blob" && type != "tree")
            throw runtime_error("corrupt tree object");

        entries.emplace_back(line.substr(second + 1),
                             type == "tree" ? ObjectType::Tree : ObjectType::Blob,
                             line.substr(first + 1, second - first - 1));
    }
    return Tree(std::move(entries));
}
