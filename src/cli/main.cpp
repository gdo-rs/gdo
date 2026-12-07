#include "cli/core/cli_core.h"
#include "cli/commands/optimize/optimize_command.h"
#include "cli/commands/analyze/analyze_command.h"
#include "cli/commands/validate/validate_command.h"
#include "cli/commands/compress/compress_command.h"
#include "cli/commands/benchmark/benchmark_command.h"
#include "common/logging/logger.h"
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    gdo::common::Logger::instance().set_level(gdo::common::LogLevel::Info);

    gdo::cli::core::CLI cli(argc, argv);
    return cli.run();
}
