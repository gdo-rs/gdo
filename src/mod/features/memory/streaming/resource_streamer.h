#pragma once
#include <string>
#include <vector>

namespace gdo::mod::features::memory::streaming {

class ResourceStreamer {
public:
    static ResourceStreamer& instance();
    void stream_texture(const std::string& path);
    void stream_audio(const std::string& path);
    void unload_unused();
    size_t get_loaded_count() const;

private:
    ResourceStreamer() = default;
    std::vector<std::string> loaded_;
};

} // namespace gdo::mod::features::memory::streaming
