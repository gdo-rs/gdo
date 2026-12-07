#pragma once
#include <Geode/Geode.hpp>

namespace gdo::mod::hooks::memory {

void install_hooks();
void uninstall_hooks();

void* onAllocate(size_t size);
void onDeallocate(void* ptr);
void onTextureLoad(const char* path);

} // namespace gdo::mod::hooks::memory
