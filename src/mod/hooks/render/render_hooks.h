#pragma once
#include <Geode/Geode.hpp>

namespace gdo::mod::hooks::render {

void install_hooks();
void uninstall_hooks();

// Hook targets
void onRenderFrame();
void onDrawCall();
void onShaderBind(uint32_t shaderId);
void onTextureBind(uint32_t textureId);

} // namespace gdo::mod::hooks::render
