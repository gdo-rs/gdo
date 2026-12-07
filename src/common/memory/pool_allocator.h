#pragma once
#include <cstddef>
#include <vector>
#include <memory>

namespace gdo::common::memory {

template<typename T>
class PoolAllocator {
public:
    explicit PoolAllocator(size_t initial_capacity = 256);
    ~PoolAllocator();

    T* allocate();
    void deallocate(T* ptr);
    void clear();
    size_t size() const { return used_; }
    size_t capacity() const { return capacity_; }

private:
    void grow();

    std::vector<T*> free_list_;
    std::vector<std::unique_ptr<T[]>> blocks_;
    size_t capacity_ = 0;
    size_t used_ = 0;
    size_t block_size_ = 64;
};

} // namespace gdo::common::memory

// Template implementation
#include "pool_allocator.tpp"
