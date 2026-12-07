#include "ui_hooks.h"
#include "common/logging/logger.h"

namespace gdo::mod::hooks::ui {

void install_hooks() {
    GDO_LOG_INFO("Installing UI hooks");
}

void uninstall_hooks() {
    GDO_LOG_INFO("Uninstalling UI hooks");
}

void onMenuOpen() {
}

void onSettingsOpen() {
}

void onModPopupOpen() {
}

} // namespace gdo::mod::hooks::ui
