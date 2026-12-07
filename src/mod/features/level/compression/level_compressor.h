#pragma once
#include <vector>
#include <cstdint>

namespace gdo::mod::features::level::compression {

struct CompressionStats {
    size_t originalSize;
    size_t compressedSize;
    double ratio;
};

class LevelCompressor {
public:
    static LevelCompressor& instance();
    std::vector<uint8_t> compress(const std::vector<uint8_t>& data);
    std::vector<uint8_t> decompress(const std::vector<uint8_t>& data);
    CompressionStats get_stats() const;

private:
    LevelCompressor() = default;
    CompressionStats lastStats_{};
};

} // namespace gdo::mod::features::level::compression
