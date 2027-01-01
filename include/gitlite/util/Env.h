#ifndef ENV_H
#define ENV_H

#include <string>

class Env {
public:
    static long long timestamp();
    static std::string author();
};

#endif