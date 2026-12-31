#ifndef GITLITE_ERROR_HPP
#define GITLITE_ERROR_HPP

#include <stdexcept>

class GitLiteError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

#endif