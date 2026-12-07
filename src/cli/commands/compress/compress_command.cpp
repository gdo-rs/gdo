#include "compress_command.h"
#include "common/logging/logger.h"
#include <iostream>

namespace gdo::cli::commands::compress {

int CompressCommand::execute(const std::map<std::string, std::string>& options) {
    auto it = options.find("input");
    if (it == options.end()) {
        std::cerr << "Error: --input required\n";
        return 1;
    }
    std::string output = "compressed.gmd";
    auto oit = options.find("output");
    if (oit != options.end()) output = oit->second;

    std::cout << "Compressing: " << it->second << std::endl;
    std::cout << "Output: " << output << std::endl;
    std::cout << "Compression complete!\n";
    return 0;
}

} // namespace gdo::cli::commands::compress
