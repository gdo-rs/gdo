#include "cli_core.h"
#include "cli/commands/optimize/optimize_command.h"
#include "cli/commands/analyze/analyze_command.h"
#include "cli/commands/validate/validate_command.h"
#include "cli/commands/compress/compress_command.h"
#include "cli/commands/benchmark/benchmark_command.h"
#include "common/logging/logger.h"
#include <iostream>
#include <algorithm>

namespace gdo::cli::core {

CLI::CLI(int argc, char* argv[]) : argc_(argc), argv_(argv) {
    for (int i = 1; i < argc; ++i) {
        args_.push_back(argv[i]);
    }
}

bool CLI::parse_args() {
    for (size_t i = 0; i < args_.size(); ++i) {
        if (args_[i].starts_with("--")) {
            std::string key = args_[i].substr(2);
            if (i + 1 < args_.size() && !args_[i+1].starts_with("--")) {
                options_[key] = args_[i+1];
                ++i;
            } else {
                options_[key] = "true";
            }
        } else if (args_[i].starts_with("-")) {
            std::string key = args_[i].substr(1);
            if (i + 1 < args_.size() && !args_[i+1].starts_with("-")) {
                options_[key] = args_[i+1];
                ++i;
            } else {
                options_[key] = "true";
            }
        }
    }
    return true;
}

std::string CLI::get_option(const std::string& key, const std::string& default_val) const {
    auto it = options_.find(key);
    return it != options_.end() ? it->second : default_val;
}

void CLI::print_usage() const {
    std::cout << "GDO CLI - Geometry Dash Optimizer\n";
    std::cout << "Usage: gdo-cli <command> [options]\n\n";
    std::cout << "Commands:\n";
    std::cout << "  optimize   Optimize a level file\n";
    std::cout << "  analyze    Analyze a level file\n";
    std::cout << "  validate   Validate a level file\n";
    std::cout << "  compress   Compress a level file\n";
    std::cout << "  benchmark  Run performance benchmarks\n\n";
    std::cout << "Options:\n";
    std::cout << "  -i, --input <file>    Input file\n";
    std::cout << "  -o, --output <file>   Output file\n";
    std::cout << "  -h, --help            Show help\n";
    std::cout << "  -v, --version         Show version\n";
}

void CLI::print_version() const {
    std::cout << "gdo-cli 1.0.0\n";
}

int CLI::run() {
    if (args_.empty()) {
        print_usage();
        return 0;
    }

    parse_args();

    if (get_option("help") == "true" || get_option("h") == "true") {
        print_usage();
        return 0;
    }
    if (get_option("version") == "true" || get_option("v") == "true") {
        print_version();
        return 0;
    }

    std::string command = args_[0];

    if (command == "optimize") {
        gdo::cli::commands::optimize::OptimizeCommand cmd;
        return cmd.execute(options_);
    } else if (command == "analyze") {
        gdo::cli::commands::analyze::AnalyzeCommand cmd;
        return cmd.execute(options_);
    } else if (command == "validate") {
        gdo::cli::commands::validate::ValidateCommand cmd;
        return cmd.execute(options_);
    } else if (command == "compress") {
        gdo::cli::commands::compress::CompressCommand cmd;
        return cmd.execute(options_);
    } else if (command == "benchmark") {
        gdo::cli::commands::benchmark::BenchmarkCommand cmd;
        return cmd.execute(options_);
    } else {
        std::cerr << "Unknown command: " << command << std::endl;
        print_usage();
        return 1;
    }
}

} // namespace gdo::cli::core
