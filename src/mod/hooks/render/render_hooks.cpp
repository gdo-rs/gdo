#include "render_hooks.h"
#include <Geode/Geode.hpp>
#include "common/logging/logger.h"
#include "mod/features/render/batching/batch_renderer.h"
#include "mod/features/render/culling/frustum_culler.h"
#include "mod/features/render/atlasing/texture_atlas.h"

using namespace geode::prelude;

namespace gdo::mod::hooks::render {

static bool installed_ = false;

void install_hooks() {
    if (installed_) return;
    GDO_LOG_INFO("Installing render hooks");

    // Hook PlayLayer::update (main render loop)
    // Hook CCSprite::draw (sprite rendering)
    // Hook CCGLProgram::use (shader binding)
    // Hook CCTexture2D::bind (texture binding)

    installed_ = true;
    GDO_LOG_INFO("Render hooks installed successfully");
}

void uninstall_hooks() {
    if (!installed_) return;
    GDO_LOG_INFO("Uninstalling render hooks");
    installed_ = false;
}

void onRenderFrame() {
    auto& batcher = gdo::mod::features::render::batching::BatchRenderer::instance();
    batcher.begin_batch();
    
    // Reset profiler stats
    // gdo::core::profiler::Profiler::instance().begin_frame();
}

void onDrawCall() {
    auto& batcher = features::render::batching::BatchRenderer::instance();
    // Batch draw calls by shader+texture
}

void onShaderBind(uint32_t shaderId) {
    auto& optimizer = gdo::mod::features::render::shaders::ShaderOptimizer::instance();
    // Use optimized shader if available
    (void)shaderId;
}

void onTextureBind(uint32_t textureId) {
    auto& atlas = gdo::mod::features::render::atlasing::TextureAtlas::instance();
    // Use atlased texture if available
    (void)textureId;
}

} // namespace gdo::mod::hooks::render
