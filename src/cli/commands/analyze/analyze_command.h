#pragma once
#include <map>
#include <string>

namespace gdo::cli::commands::analyze {

class AnalyzeCommand {
public:
    int execute(const std::map<std::string, std::string>& options);
};

} // namespace gdo::cli::commands::analyze
