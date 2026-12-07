#include "level_hooks.h"
#include "common/logging/logger.h"

namespace gdo::mod::hooks::level {

void install_hooks() {
    GDO_LOG_INFO("Installing level hooks");
}

void uninstall_hooks() {
    GDO_LOG_INFO("Uninstalling level hooks");
}

void onLevelLoad(const char* levelName) {
    GDO_LOG_INFO(std::string("Level loaded: ") + (levelName ? levelName : "unknown"));
}

void onLevelSave() {
    GDO_LOG_INFO("Level saved");
}

void onObjectPlace(uint32_t objectId) {
    (void)objectId;
}

} // namespace gdo::mod::hooks::level
