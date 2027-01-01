#ifndef GITLITE_ERROR_H
#define GITLITE_ERROR_H

#include <stdexcept>

class GitLiteError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

#endif