#include "config.h"
#include <fstream>
#include <iostream>

namespace gdo::common {

Config& Config::instance() {
    static Config instance;
    return instance;
}

void Config::load(const std::string& path) {
    // TODO: Parse JSON config file
    (void)path;
}

void Config::save(const std::string& path) const {
    // TODO: Write JSON config file
    (void)path;
}

} // namespace gdo::common
