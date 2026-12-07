#pragma once
#include <vector>
#include <cstdint>

namespace gdo::mod::features::memory::pools {

class PoolManager {
public:
    static PoolManager& instance();
    void init();
    void* allocate(size_t size);
    void deallocate(void* ptr, size_t size);
    void report_stats();

private:
    PoolManager() = default;
    bool initialized_ = false;
};

} // namespace gdo::mod::features::memory::pools
