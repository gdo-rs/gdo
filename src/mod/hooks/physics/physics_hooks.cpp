#include "physics_hooks.h"
#include "common/logging/logger.h"

namespace gdo::mod::hooks::physics {

void install_hooks() {
    GDO_LOG_INFO("Installing physics hooks");
}

void uninstall_hooks() {
    GDO_LOG_INFO("Uninstalling physics hooks");
}

void onPhysicsUpdate(float dt) {
    (void)dt;
}

void onCollisionCheck() {
}

void onObjectUpdate(uint32_t objectId) {
    (void)objectId;
}

} // namespace gdo::mod::hooks::physics
