#include "gitlite/objects/Blob.h"

#include <utility>


Blob::Blob(std::string data) : data_(std::move(data)) {}

const std::string& Blob::data() const { 
    return data_; 
}

std::string Blob::serialize() const {
     return data_; 
}

Blob Blob::deserialize(const std::string& raw) { 
    return Blob(raw); 
}

