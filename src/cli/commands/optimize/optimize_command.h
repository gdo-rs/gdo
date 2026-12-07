#pragma once
#include <map>
#include <string>

namespace gdo::cli::commands::optimize {

class OptimizeCommand {
public:
    int execute(const std::map<std::string, std::string>& options);
    
private:
    std::string read_file(const std::string& path);
    void write_file(const std::string& path, const std::string& data);
};

} // namespace gdo::cli::commands::optimize
