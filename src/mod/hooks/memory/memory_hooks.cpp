#include "memory_hooks.h"
#include "common/logging/logger.h"

namespace gdo::mod::hooks::memory {

void install_hooks() {
    GDO_LOG_INFO("Installing memory hooks");
}

void uninstall_hooks() {
    GDO_LOG_INFO("Uninstalling memory hooks");
}

void* onAllocate(size_t size) {
    return malloc(size);
}

void onDeallocate(void* ptr) {
    free(ptr);
}

void onTextureLoad(const char* path) {
    (void)path;
}

} // namespace gdo::mod::hooks::memory
