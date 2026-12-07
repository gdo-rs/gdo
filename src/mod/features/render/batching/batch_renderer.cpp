#include "batch_renderer.h"
#include <map>

namespace gdo::mod::features::render::batching {

BatchRenderer& BatchRenderer::instance() {
    static BatchRenderer instance;
    return instance;
}

void BatchRenderer::begin_batch() { batches_.clear(); }
void BatchRenderer::end_batch() {}
void BatchRenderer::submit(uint32_t shader, uint32_t texture, const void* data, size_t size) {
    BatchKey key{shader, texture};
    auto& batch = batches_[key];
    const auto* bytes = static_cast<const uint8_t*>(data);
    batch.insert(batch.end(), bytes, bytes + size);
}
size_t BatchRenderer::get_batch_count() const { return batches_.size(); }
void BatchRenderer::clear() { batches_.clear(); }

} // namespace gdo::mod::features::render::batching
