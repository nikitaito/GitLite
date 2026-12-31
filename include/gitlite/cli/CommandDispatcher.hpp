#ifndef COMMAND_DISPATCHER_HPP
#define COMMAND_DISPATCHER_HPP

#include <functional>
#include <map>
#include <string>
#include <vector>

class CommandDispatcher {
public:
    using Handler = std::function<int(const std::vector<std::string>&)>;

    void add(const std::string&, const Handler&);
    int run(const std::vector<std::string>&) const;

private:
    std::map<std::string, Handler> handlers;
};

#endif