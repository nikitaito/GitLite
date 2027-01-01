#ifndef ENV_HPP
#define ENV_HPP

#include <string>

class Env {
public:
    static long long timestamp();
    static std::string author();
};

#endif