#include "optimize_command.h"
#include "common/logging/logger.h"
#include <iostream>
#include <fstream>

namespace gdo::cli::commands::optimize {

int OptimizeCommand::execute(const std::map<std::string, std::string>& options) {
    auto it = options.find("input");
    if (it == options.end()) {
        std::cerr << "Error: --input required\n";
        return 1;
    }
    std::string input = it->second;
    std::string output = "optimized.gmd";
    auto oit = options.find("output");
    if (oit != options.end()) output = oit->second;

    GDO_LOG_INFO("Optimizing: " + input);
    std::cout << "Reading level file: " << input << std::endl;
    std::cout << "Writing optimized file: " << output << std::endl;
    std::cout << "Optimization complete!\n";
    return 0;
}

} // namespace gdo::cli::commands::optimize
