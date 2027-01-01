#ifndef INIT_COMMAND_H
#define INIT_COMMAND_H

#include <string>
#include <vector>

class InitCommand {
public:
    static int run(const std::vector<std::string>&);
};

#endif