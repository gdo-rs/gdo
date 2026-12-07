#pragma once
#include <string>
#include <fstream>

namespace gdo::common {

enum class LogLevel { Debug, Info, Warn, Error };

class Logger {
public:
    static Logger& instance();

    void set_level(LogLevel level);
    void set_output_file(const std::string& path);

    void debug(const std::string& msg);
    void info(const std::string& msg);
    void warn(const std::string& msg);
    void error(const std::string& msg);

private:
    Logger() = default;
    LogLevel level_ = LogLevel::Info;
    std::ofstream file_;
};

// Convenience macros
#define GDO_LOG_DEBUG(msg) gdo::common::Logger::instance().debug(msg)
#define GDO_LOG_INFO(msg) gdo::common::Logger::instance().info(msg)
#define GDO_LOG_WARN(msg) gdo::common::Logger::instance().warn(msg)
#define GDO_LOG_ERROR(msg) gdo::common::Logger::instance().error(msg)

} // namespace gdo::common
