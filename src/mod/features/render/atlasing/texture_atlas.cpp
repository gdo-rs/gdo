#include "texture_atlas.h"

namespace gdo::mod::features::render::atlasing {

TextureAtlas& TextureAtlas::instance() {
    static TextureAtlas instance;
    return instance;
}

void TextureAtlas::add_texture(uint32_t id, uint32_t w, uint32_t h) {
    TextureRegion region{id, 0, 0, 1, 1, w, h};
    regions_.push_back(region);
}

TextureRegion TextureAtlas::get_region(uint32_t id) const {
    for (const auto& r : regions_) {
        if (r.textureId == id) return r;
    }
    return {id, 0, 0, 1, 1, 0, 0};
}

uint32_t TextureAtlas::get_atlas_texture() const { return atlasTexture_; }
void TextureAtlas::rebuild() {}

} // namespace gdo::mod::features::render::atlasing
