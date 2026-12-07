#pragma once
#include <string>
#include <map>

namespace gdo::mod::features::render::shaders {

class ShaderOptimizer {
public:
    static ShaderOptimizer& instance();
    void register_shader(uint32_t id, const std::string& source);
    std::string optimize(const std::string& source);
    uint32_t get_cached_shader(uint32_t originalId) const;

private:
    ShaderOptimizer() = default;
    std::map<uint32_t, std::string> shaders_;
    std::map<uint32_t, uint32_t> cache_;
};

} // namespace gdo::mod::features::render::shaders
