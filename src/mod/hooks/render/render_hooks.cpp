#include "render_hooks.h"
#include <Geode/Geode.hpp>
#include "common/logging/logger.h"
#include "mod/features/render/batching/batch_renderer.h"
#include "mod/features/render/culling/frustum_culler.h"
#include "mod/features/render/atlasing/texture_atlas.h"
#include "mod/features/render/shaders/shader_optimizer.h"
#include "core/profiler/profiler.h"

using namespace geode::prelude;

namespace gdo::mod::hooks::render {

static bool installed_ = false;

// Geode hooks using $modify macro
// These hooks intercept GD's rendering pipeline

class $modify(GDORenderHooks, PlayLayer) {
    void update(float dt) {
        // Frustum culling before render
        auto& culler = gdo::mod::features::render::culling::FrustumCuller::instance();
        culler.update_frustum();
        
        // Begin batch
        auto& batcher = gdo::mod::features::render::batching::BatchRenderer::instance();
        batcher.begin_batch();
        
        // Call original
        PlayLayer::update(dt);
        
        // End batch and flush
        batcher.end_batch();
        
        // Update profiler
        gdo::core::profiler::Profiler::instance().end_frame();
    }
};

class $modify(GDOShaderHooks, CCGLProgram) {
    void use() {
        auto& optimizer = gdo::mod::features::render::shaders::ShaderOptimizer::instance();
        // Use optimized shader if available
        CCGLProgram::use();
    }
};

class $modify(GDOTextureHooks, CCTexture2D) {
    void bind() {
        auto& atlas = gdo::mod::features::render::atlasing::TextureAtlas::instance();
        // Use atlased texture if available
        CCTexture2D::bind();
    }
};

void install_hooks() {
    if (installed_) return;
    GDO_LOG_INFO("Installing render hooks");
    
    // Hooks are installed automatically by Geode's $modify system
    // when the mod is loaded
    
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
    gdo::core::profiler::Profiler::instance().begin_frame();
}

void onDrawCall() {
    auto& batcher = gdo::mod::features::render::batching::BatchRenderer::instance();
    // Batch draw calls by shader+texture
}

void onShaderBind(uint32_t shaderId) {
    auto& optimizer = gdo::mod::features::render::shaders::ShaderOptimizer::instance();
    (void)shaderId;
}

void onTextureBind(uint32_t textureId) {
    auto& atlas = gdo::mod::features::render::atlasing::TextureAtlas::instance();
    (void)textureId;
}

} // namespace gdo::mod::hooks::render
