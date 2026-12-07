#include "profiler.h"

namespace gdo::core::profiler {

Profiler& Profiler::instance() {
    static Profiler instance;
    return instance;
}

void Profiler::begin_frame() {
    frame_start_ = std::chrono::high_resolution_clock::now();
    current_ = {};
}

void Profiler::end_frame() {
    auto now = std::chrono::high_resolution_clock::now();
    current_.frameTimeMs = std::chrono::duration<double, std::milli>(now - frame_start_).count();
    frames_.push_back(current_);
    if (frames_.size() > 300) frames_.erase(frames_.begin());
}

void Profiler::record_draw_calls(uint32_t count) { current_.drawCalls = count; }
void Profiler::record_triangles(uint32_t count) { current_.triangles = count; }
void Profiler::record_culled(uint32_t count) { current_.objectsCulled = count; }

std::vector<FrameData> Profiler::get_frames(size_t count) const {
    size_t start = frames_.size() > count ? frames_.size() - count : 0;
    return std::vector<FrameData>(frames_.begin() + start, frames_.end());
}

void Profiler::reset() { frames_.clear(); }

double Profiler::get_avg_fps() const {
    if (frames_.empty()) return 0.0;
    double sum = 0.0;
    for (const auto& f : frames_) sum += f.frameTimeMs;
    double avg = sum / frames_.size();
    return avg > 0 ? 1000.0 / avg : 0.0;
}

double Profiler::get_avg_frame_time() const {
    if (frames_.empty()) return 0.0;
    double sum = 0.0;
    for (const auto& f : frames_) sum += f.frameTimeMs;
    return sum / frames_.size();
}

} // namespace gdo::core::profiler
