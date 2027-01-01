#ifndef COMMAND_DISPATCHER_H
#define COMMAND_DISPATCHER_H


#include <map>
#include <string>
#include <vector>

class CommandDispatcher {
public:
    using Handler = int (*)(const std::vector<std::string>&);

    void add(const std::string&, Handler);
    int run(const std::vector<std::string>&) const;

private:
    std::map<std::string, Handler> handlers;
};

#endif