#include "gitlite/objects/Entry.h"

#include <stdexcept>
#include <utility>

using namespace std;

Entry::Entry(string name, ObjectType type, string hash): name_(std::move(name)), type_(type), hash_(std::move(hash)) {
    
    if (name_.empty() || name_.find('\n') != string::npos)
        throw runtime_error("invalid file name");
    if (type_ == ObjectType::Commit)
        throw runtime_error("invalid entry type");
}

const string& Entry::name() const { 
    return name_; 
}

ObjectType Entry::type() const { 
    return type_; 
}

const string& Entry::hash() const { 
    return hash_; 
}


