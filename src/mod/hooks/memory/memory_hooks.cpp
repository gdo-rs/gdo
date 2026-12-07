#include "memory_hooks.h"
#include <Geode/Geode.hpp>
#include "common/logging/logger.h"
#include "mod/features/memory/pools/pool_manager.h"
#include "mod/features/memory/streaming/resource_streamer.h"
#include "mod/features/memory/gc/gc_optimizer.h"

using namespace geode::prelude;

namespace gdo::mod::hooks::memory {

static bool installed_ = false;

// Geode hooks for memory management

class $modify(GDOMemoryHooks, CCTextureCache) {
    CCTexture2D* addImage(const char* fileimage, bool forPVR) {
        auto& streamer = gdo::mod::features::memory::streaming::ResourceStreamer::instance();
        streamer.stream_texture(fileimage ? fileimage : "");
        
        return CCTextureCache::addImage(fileimage, forPVR);
    }
};

class $modify(GDOAudioHooks, FMOD::System) {
    // Hook audio loading for streaming
};

void install_hooks() {
    if (installed_) return;
    GDO_LOG_INFO("Installing memory hooks");
    
    auto& pools = gdo::mod::features::memory::pools::PoolManager::instance();
    pools.init();
    
    auto& gc = gdo::mod::features::memory::gc::GCOptimizer::instance();
    gc.start_monitoring();
    
    installed_ = true;
    GDO_LOG_INFO("Memory hooks installed successfully");
}

void uninstall_hooks() {
    if (!installed_) return;
    GDO_LOG_INFO("Uninstalling memory hooks");
    
    auto& gc = gdo::mod::features::memory::gc::GCOptimizer::instance();
    gc.stop_monitoring();
    
    installed_ = false;
}

void* onAllocate(size_t size) {
    auto& pools = gdo::mod::features::memory::pools::PoolManager::instance();
    return pools.allocate(size);
}

void onDeallocate(void* ptr) {
    auto& pools = gdo::mod::features::memory::pools::PoolManager::instance();
    pools.deallocate(ptr, 0);
}

void onTextureLoad(const char* path) {
    auto& streamer = gdo::mod::features::memory::streaming::ResourceStreamer::instance();
    streamer.stream_texture(path ? path : "");
}

} // namespace gdo::mod::hooks::memory
