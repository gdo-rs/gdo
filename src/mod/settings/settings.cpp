#include "settings.h"
#include "common/logging/logger.h"

namespace gdo::mod::settings {

void register_settings() {
    GDO_LOG_INFO("Registering GDO settings");
}

void on_setting_changed(const std::string& key) {
    GDO_LOG_INFO("Setting changed: " + key);
}

} // namespace gdo::mod::settings
