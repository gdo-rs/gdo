#pragma once
#include <vector>
#include <cstdint>

namespace gdo::mod::features::render::atlasing {

struct TextureRegion {
    uint32_t textureId;
    float u0, v0, u1, v1;
    uint32_t width, height;
};

class TextureAtlas {
public:
    static TextureAtlas& instance();
    void add_texture(uint32_t id, uint32_t w, uint32_t h);
    TextureRegion get_region(uint32_t id) const;
    uint32_t get_atlas_texture() const;
    void rebuild();

private:
    TextureAtlas() = default;
    std::vector<TextureRegion> regions_;
    uint32_t atlasTexture_ = 0;
};

} // namespace gdo::mod::features::render::atlasing
