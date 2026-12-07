#pragma once
#include <Geode/Geode.hpp>

namespace gdo::mod::hooks::level {

void install_hooks();
void uninstall_hooks();

void onLevelLoad(const char* levelName);
void onLevelSave();
void onObjectPlace(uint32_t objectId);

} // namespace gdo::mod::hooks::level
