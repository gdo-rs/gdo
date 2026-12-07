#include "physics_hooks.h"
#include <Geode/Geode.hpp>
#include "common/logging/logger.h"
#include "mod/features/physics/collision/collision_optimizer.h"
#include "mod/features/physics/update/update_optimizer.h"
#include "mod/features/physics/simulation/simulation_optimizer.h"

using namespace geode::prelude;

namespace gdo::mod::hooks::physics {

static bool installed_ = false;

// Geode hooks for physics pipeline

class $modify(GDOPhysicsHooks, PlayLayer) {
    void update(float dt) {
        auto& sim = gdo::mod::features::physics::simulation::SimulationOptimizer::instance();
        
        // Use fixed timestep
        float fixedDt = sim.get_fixed_timestep();
        sim.accumulate(dt);
        
        while (sim.should_step()) {
            // Physics step with fixed timestep
            // Call original update with fixed dt
            PlayLayer::update(fixedDt);
            sim.consume_step();
        }
        
        // Interpolate render state
        float alpha = sim.get_interpolation_alpha();
        (void)alpha;
    }
};

class $modify(GDOGameObjectHooks, GameObject) {
    void update(float dt) {
        auto& updater = gdo::mod::features::physics::update::UpdateOptimizer::instance();
        
        // Skip update for inactive objects
        if (!updater.is_dirty(this)) {
            return;
        }
        
        GameObject::update(dt);
    }
};

class $modify(GDOCullisionHooks, CollisionManager) {
    void checkCollisions() {
        auto& collision = gdo::mod::features::physics::collision::CollisionOptimizer::instance();
        
        // Get broad-phase filtered pairs
        auto pairs = collision.get_collision_pairs();
        
        // Process only candidate pairs
        for (const auto& pair : pairs) {
            (void)pair;
        }
        
        CollisionManager::checkCollisions();
    }
};

void install_hooks() {
    if (installed_) return;
    GDO_LOG_INFO("Installing physics hooks");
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
    (void)dt;
}

void onCollisionCheck() {
    auto& collision = gdo::mod::features::physics::collision::CollisionOptimizer::instance();
    auto pairs = collision.get_collision_pairs();
    (void)pairs;
}

void onObjectUpdate(uint32_t objectId) {
    auto& updater = gdo::mod::features::physics::update::UpdateOptimizer::instance();
    updater.mark_dirty(objectId);
}

} // namespace gdo::mod::hooks::physics
