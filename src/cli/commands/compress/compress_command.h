#pragma once
#include <map>
#include <string>

namespace gdo::cli::commands::compress {

class CompressCommand {
public:
    int execute(const std::map<std::string, std::string>& options);
};

} // namespace gdo::cli::commands::compress
