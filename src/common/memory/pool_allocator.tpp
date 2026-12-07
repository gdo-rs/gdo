#pragma once
#include "pool_allocator.h"
#include <new>

namespace gdo::common::memory {

template<typename T>
PoolAllocator<T>::PoolAllocator(size_t initial_capacity) {
    block_size_ = initial_capacity;
    grow();
}

template<typename T>
PoolAllocator<T>::~PoolAllocator() = default;

template<typename T>
T* PoolAllocator<T>::allocate() {
    if (free_list_.empty()) grow();
    T* ptr = free_list_.back();
    free_list_.pop_back();
    ++used_;
    return ptr;
}

template<typename T>
void PoolAllocator<T>::deallocate(T* ptr) {
    free_list_.push_back(ptr);
    --used_;
}

template<typename T>
void PoolAllocator<T>::clear() {
    free_list_.clear();
    blocks_.clear();
    capacity_ = 0;
    used_ = 0;
}

template<typename T>
void PoolAllocator<T>::grow() {
    auto block = std::make_unique<T[]>(block_size_);
    for (size_t i = 0; i < block_size_; ++i) {
        free_list_.push_back(&block[i]);
    }
    capacity_ += block_size_;
    blocks_.push_back(std::move(block));
}

} // namespace gdo::common::memory
