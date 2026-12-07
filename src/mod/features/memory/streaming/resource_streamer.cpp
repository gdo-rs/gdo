#include "resource_streamer.h"

namespace gdo::mod::features::memory::streaming {

ResourceStreamer& ResourceStreamer::instance() {
    static ResourceStreamer instance;
    return instance;
}

void ResourceStreamer::stream_texture(const std::string& path) { loaded_.push_back(path); }
void ResourceStreamer::stream_audio(const std::string& path) { loaded_.push_back(path); }
void ResourceStreamer::unload_unused() {}
size_t ResourceStreamer::get_loaded_count() const { return loaded_.size(); }

} // namespace gdo::mod::features::memory::streaming
