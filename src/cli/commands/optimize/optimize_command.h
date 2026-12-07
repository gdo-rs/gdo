#pragma once
#include <map>
#include <string>

namespace gdo::cli::commands::optimize {

class OptimizeCommand {
public:
    int execute(const std::map<std::string, std::string>& options);
};

} // namespace gdo::cli::commands::optimize
