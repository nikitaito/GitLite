#ifndef INIT_COMMAND_HPP
#define INIT_COMMAND_HPP

#include <string>
#include <vector>

class InitCommand {
public:
    static int run(const std::vector<std::string>&);
};

#endif