#include "level_compressor.h"

namespace gdo::mod::features::level::compression {

LevelCompressor& LevelCompressor::instance() {
    static LevelCompressor instance;
    return instance;
}

std::vector<uint8_t> LevelCompressor::compress(const std::vector<uint8_t>& data) {
    // Simple RLE
    std::vector<uint8_t> result;
    size_t i = 0;
    while (i < data.size()) {
        uint8_t byte = data[i];
        size_t count = 1;
        while (i + count < data.size() && data[i + count] == byte && count < 255) ++count;
        if (count > 3) {
            result.push_back(0xFF);
            result.push_back(byte);
            result.push_back(static_cast<uint8_t>(count));
            i += count;
        } else {
            result.push_back(byte);
            ++i;
        }
    }
    lastStats_ = {data.size(), result.size(), result.size() * 1.0 / data.size()};
    return result;
}

std::vector<uint8_t> LevelCompressor::decompress(const std::vector<uint8_t>& data) {
    std::vector<uint8_t> result;
    size_t i = 0;
    while (i < data.size()) {
        if (data[i] == 0xFF && i + 2 < data.size()) {
            uint8_t byte = data[i + 1];
            uint8_t count = data[i + 2];
            result.insert(result.end(), count, byte);
            i += 3;
        } else {
            result.push_back(data[i]);
            ++i;
        }
    }
    return result;
}

CompressionStats LevelCompressor::get_stats() const { return lastStats_; }

} // namespace gdo::mod::features::level::compression
