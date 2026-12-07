#include "shader_optimizer.h"

namespace gdo::mod::features::render::shaders {

ShaderOptimizer& ShaderOptimizer::instance() {
    static ShaderOptimizer instance;
    return instance;
}

void ShaderOptimizer::register_shader(uint32_t id, const std::string& source) {
    shaders_[id] = source;
}

std::string ShaderOptimizer::optimize(const std::string& source) {
    // TODO: Implement shader optimization (dead code elimination, etc.)
    return source;
}

uint32_t ShaderOptimizer::get_cached_shader(uint32_t originalId) const {
    auto it = cache_.find(originalId);
    return it != cache_.end() ? it->second : originalId;
}

} // namespace gdo::mod::features::render::shaders
