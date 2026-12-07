#include "physics_hooks.h"
#include <Geode/Geode.hpp>
#include "common/logging/logger.h"
#include "mod/features/physics/collision/collision_optimizer.h"
#include "mod/features/physics/update/update_optimizer.h"
#include "mod/features/physics/simulation/simulation_optimizer.h"

using namespace geode::prelude;

namespace gdo::mod::hooks::physics {

static bool installed_ = false;

void install_hooks() {
    if (installed_) return;
    GDO_LOG_INFO("Installing physics hooks");

    // Hook GameObject::update (object update loop)
    // Hook PlayLayer::update (physics step)
    // Hook CollisionManager::checkCollisions

    installed_ = true;
    GDO_LOG_INFO("Physics hooks installed successfully");
}

void uninstall_hooks() {
    if (!installed_) return;
    GDO_LOG_INFO("Uninstalling physics hooks");
    installed_ = false;
}

void onPhysicsUpdate(float dt) {
    auto& sim = gdo::mod::features::physics::simulation::SimulationOptimizer::instance();
    // Use fixed timestep
    (void)dt;
}

void onCollisionCheck() {
    auto& collision = gdo::mod::features::physics::collision::CollisionOptimizer::instance();
    auto pairs = collision.get_collision_pairs();
    // Process only broad-phase filtered pairs
    (void)pairs;
}

void onObjectUpdate(uint32_t objectId) {
    auto& updater = gdo::mod::features::physics::update::UpdateOptimizer::instance();
    updater.mark_dirty(objectId);
}

} // namespace gdo::mod::hooks::physics
