#include "gitlite/objects/Commit.h"

#include <sstream>
#include <stdexcept>
#include <utility>

using namespace std;

Commit::Commit(string tree, vector<string> parents,string author, int64_t time, string message)
    : tree_(std::move(tree)), parents_(std::move(parents)),author_(std::move(author)), time_(time), message_(std::move(message)) {

    if (author_.find('\n') != string::npos)
        throw runtime_error("invalid author");
}

const string& Commit::tree() const { 
    return tree_; 
}

const vector<string>& Commit::parents() const { 
    return parents_; 
}

const string& Commit::author() const { 
    return author_; 
}

int64_t Commit::time() const { 
    return time_; 
}

const string& Commit::message() const { 
    return message_; 
}


string Commit::serialize() const {
    string out = "tree " + tree_ + "\n";
    for (const string& p : parents_) 
        out += "parent " + p + "\n";

    out += "author " + author_ + "\n";
    out += "time " + to_string(time_) + "\n";
    out += "\n" + message_;
    return out;
}

Commit Commit::deserialize(const string& raw) {
    const auto split = raw.find("\n\n");

    if (split == string::npos)
        throw runtime_error("corrupt commit object");

    string tree, author;
    vector<string> parents;
    int64_t time = 0;

    istringstream header(raw.substr(0, split));
    string line;

    while (getline(header, line)) {
        const auto space = line.find(' ');
        if (space == string::npos)
            throw runtime_error("corrupt commit object");

        const string key = line.substr(0, space);
        const string value = line.substr(space + 1);

        if (key == "tree") 
            tree = value;
        else if (key == "parent") 
            parents.push_back(value);
        else if (key == "author") 
            author = value;
        else if (key == "time") 
            time = stoll(value);
        else 
            throw runtime_error("corrupt commit object");
    }
    return Commit(tree, parents, author, time, raw.substr(split + 2));
}

