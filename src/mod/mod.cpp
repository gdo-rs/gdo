#include <Geode/Geode.hpp>
#include "common/logging/logger.h"
#include "mod/settings/settings.h"
#include "mod/hooks/render/render_hooks.h"
#include "mod/hooks/physics/physics_hooks.h"
#include "mod/hooks/memory/memory_hooks.h"
#include "mod/hooks/level/level_hooks.h"
#include "mod/hooks/ui/ui_hooks.h"
#include "mod/features/render/batching/batch_renderer.h"
#include "mod/features/render/culling/frustum_culler.h"
#include "mod/features/render/shaders/shader_optimizer.h"
#include "mod/features/render/atlasing/texture_atlas.h"
#include "mod/features/physics/collision/collision_optimizer.h"
#include "mod/features/physics/update/update_optimizer.h"
#include "mod/features/physics/simulation/simulation_optimizer.h"
#include "mod/features/memory/pools/pool_manager.h"
#include "mod/features/memory/streaming/resource_streamer.h"
#include "mod/features/memory/gc/gc_optimizer.h"
#include "mod/features/level/cleanup/unused_remover.h"
#include "mod/features/level/compression/level_compressor.h"
#include "mod/features/level/validation/level_validator.h"
#include "core/scheduler/task_scheduler.h"

using namespace geode::prelude;

$on_mod(Loaded) {
    GDO_LOG_INFO("GDO v0.0.1-alpha loaded");

    // Initialize task scheduler
    gdo::core::scheduler::TaskScheduler::instance().init();

    // Register settings
    gdo::mod::settings::register_settings();

    // Install hooks based on settings
    auto& settings = Mod::get()->getSettings();

    if (settings.getBool("render-optimization")) {
        GDO_LOG_INFO("Render optimization enabled");
        gdo::mod::hooks::render::install_hooks();
    }
    if (settings.getBool("physics-optimization")) {
        GDO_LOG_INFO("Physics optimization enabled");
        gdo::mod::hooks::physics::install_hooks();
    }
    if (settings.getBool("memory-optimization")) {
        GDO_LOG_INFO("Memory optimization enabled");
        gdo::mod::hooks::memory::install_hooks();
    }

    gdo::mod::hooks::level::install_hooks();
    gdo::mod::hooks::ui::install_hooks();

    // Initialize simulation optimizer
    auto& sim = gdo::mod::features::physics::simulation::SimulationOptimizer::instance();
    sim.set_fixed_timestep(1.0f / settings.getInt("target-fps"));
    sim.enable_interpolation(true);

    GDO_LOG_INFO("GDO initialization complete");
}

$on_mod(Unloaded) {
    GDO_LOG_INFO("GDO unloaded");

    gdo::mod::hooks::render::uninstall_hooks();
    gdo::mod::hooks::physics::uninstall_hooks();
    gdo::mod::hooks::memory::uninstall_hooks();
    gdo::mod::hooks::level::uninstall_hooks();
    gdo::mod::hooks::ui::uninstall_hooks();

    gdo::core::scheduler::TaskScheduler::instance().shutdown();
}
