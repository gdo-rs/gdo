#pragma once
#include <Geode/Geode.hpp>

namespace gdo::mod::hooks::physics {

void install_hooks();
void uninstall_hooks();

void onPhysicsUpdate(float dt);
void onCollisionCheck();
void onObjectUpdate(uint32_t objectId);

} // namespace gdo::mod::hooks::physics
