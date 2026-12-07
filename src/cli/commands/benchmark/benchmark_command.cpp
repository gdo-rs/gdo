#include "benchmark_command.h"
#include "common/logging/logger.h"
#include <iostream>
#include <chrono>

namespace gdo::cli::commands::benchmark {

int BenchmarkCommand::execute(const std::map<std::string, std::string>& options) {
    int iterations = 100;
    auto it = options.find("iterations");
    if (it != options.end()) iterations = std::stoi(it->second);

    std::cout << "Running " << iterations << " benchmark iterations...\n";

    auto start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < iterations; ++i) {
        // Benchmark placeholder
    }
    auto end = std::chrono::high_resolution_clock::now();
    auto ms = std::chrono::duration<double, std::milli>(end - start).count();

    std::cout << "Completed in " << ms << " ms\n";
    std::cout << "Avg per iteration: " << (ms / iterations) << " ms\n";
    return 0;
}

} // namespace gdo::cli::commands::benchmark
