#include "logger.h"
#include <iostream>
#include <chrono>
#include <iomanip>

namespace gdo::common {

Logger& Logger::instance() {
    static Logger instance;
    return instance;
}

void Logger::set_level(LogLevel level) { level_ = level; }

void Logger::set_output_file(const std::string& path) {
    file_.open(path, std::ios::app);
}

void Logger::debug(const std::string& msg) {
    if (level_ <= LogLevel::Debug) std::cout << "[DEBUG] " << msg << std::endl;
}
void Logger::info(const std::string& msg) {
    if (level_ <= LogLevel::Info) std::cout << "[INFO] " << msg << std::endl;
}
void Logger::warn(const std::string& msg) {
    if (level_ <= LogLevel::Warn) std::cerr << "[WARN] " << msg << std::endl;
}
void Logger::error(const std::string& msg) {
    if (level_ <= LogLevel::Error) std::cerr << "[ERROR] " << msg << std::endl;
}

} // namespace gdo::common
