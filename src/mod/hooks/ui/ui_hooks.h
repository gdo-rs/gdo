#pragma once
#include <Geode/Geode.hpp>

namespace gdo::mod::hooks::ui {

void install_hooks();
void uninstall_hooks();

void onMenuOpen();
void onSettingsOpen();
void onModPopupOpen();

} // namespace gdo::mod::hooks::ui
