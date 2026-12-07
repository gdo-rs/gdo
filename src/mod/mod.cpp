#include <Geode/Geode.hpp>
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
    GDO_LOG_INFO("GDO v1.0.0 loaded");

    // Initialize task scheduler
    gdo::core::scheduler::TaskScheduler::instance().init();

    // Initialize features based on settings
    auto& settings = Mod::get()->getSettings();

    if (settings.getBool("render-optimization")) {
        GDO_LOG_INFO("Render optimization enabled");
        // Setup render hooks and features
    }
    if (settings.getBool("physics-optimization")) {
        GDO_LOG_INFO("Physics optimization enabled");
    }
    if (settings.getBool("memory-optimization")) {
        GDO_LOG_INFO("Memory optimization enabled");
    }

    GDO_LOG_INFO("GDO initialization complete");
}

$on_mod(Unloaded) {
    GDO_LOG_INFO("GDO unloaded");
    gdo::core::scheduler::TaskScheduler::instance().shutdown();
}
