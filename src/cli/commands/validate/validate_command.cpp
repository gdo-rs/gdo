#include "validate_command.h"
#include "common/logging/logger.h"
#include "core/analysis/gmd_parser.h"
#include <iostream>
#include <fstream>
#include <sstream>

namespace gdo::cli::commands::validate {

static std::string read_file(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) return "";
    std::ostringstream ss;
    ss << file.rdbuf();
    return ss.str();
}

int ValidateCommand::execute(const std::map<std::string, std::string>& options) {
    auto it = options.find("input");
    if (it == options.end()) {
        std::cerr << "Error: --input required\n";
        return 1;
    }

    std::string data = read_file(it->second);
    if (data.empty()) {
        std::cerr << "Error: Empty or unreadable file\n";
        return 1;
    }

    auto level = gdo::core::analysis::GMDParser::parse(data);
    bool valid = gdo::core::analysis::GMDParser::validate(level);

    std::cout << "Validating: " << it->second << std::endl;
    if (valid) {
        std::cout << "Result: VALID" << std::endl;
        std::cout << "Objects: " << level.objects.size() << std::endl;
        return 0;
    } else {
        std::cout << "Result: INVALID" << std::endl;
        return 1;
    }
}

} // namespace gdo::cli::commands::validate
