#include "pool_manager.h"
#include "common/logging/logger.h"

namespace gdo::mod::features::memory::pools {

PoolManager& PoolManager::instance() {
    static PoolManager instance;
    return instance;
}

void PoolManager::init() {
    initialized_ = true;
    GDO_LOG_INFO("Memory pool manager initialized");
}

void* PoolManager::allocate(size_t size) { return malloc(size); }
void PoolManager::deallocate(void* ptr, size_t size) { (void)size; free(ptr); }
void PoolManager::report_stats() {
    GDO_LOG_INFO("Memory pool stats: OK");
}

} // namespace gdo::mod::features::memory::pools
