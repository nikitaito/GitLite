#pragma once
#include <functional>
#include <map>
#include <ostream>
#include <string>
#include <vector>

namespace gitlite {

class CommandDispatcher {
public:
    // Receives the arguments after the command name and returns the exit code.
    using Handler = std::function<int(const std::vector<std::string>&)>;

    void add(const std::string& name, Handler handler);
    // args excludes the program name. Never throws for command failures.
    int run(const std::vector<std::string>& args, std::ostream& err) const;

private:
    void printUsage(std::ostream& err) const;

    std::map<std::string, Handler> handlers_;
};

}  // namespace gitlite
