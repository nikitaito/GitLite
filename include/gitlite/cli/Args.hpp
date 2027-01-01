#ifndef ARGS_HPP
#define ARGS_HPP

#include <map>
#include <set>
#include <string>
#include <vector>

struct Args {
    std::set<std::string> flags;
    std::map<std::string, std::string> options;
    std::vector<std::string> positionals;
    std::vector<std::string> paths;

    static Args parse(const std::vector<std::string>&,
                      const std::set<std::string>& = {},
                      const std::set<std::string>& = {});
};

#endif