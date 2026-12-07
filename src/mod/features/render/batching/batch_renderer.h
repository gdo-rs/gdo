#pragma once
#include <vector>
#include <cstdint>

namespace gdo::mod::features::render::batching {

struct BatchKey {
    uint32_t shader;
    uint32_t texture;
    bool operator<(const BatchKey& o) const {
        if (shader != o.shader) return shader < o.shader;
        return texture < o.texture;
    }
};

class BatchRenderer {
public:
    static BatchRenderer& instance();
    void begin_batch();
    void end_batch();
    void submit(uint32_t shader, uint32_t texture, const void* data, size_t size);
    size_t get_batch_count() const;
    void clear();

private:
    BatchRenderer() = default;
    std::map<BatchKey, std::vector<uint8_t>> batches_;
};

} // namespace gdo::mod::features::render::batching
