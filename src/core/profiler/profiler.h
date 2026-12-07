#pragma once
#include <chrono>
#include <vector>
#include <string>

namespace gdo::core::profiler {

struct FrameData {
    double frameTimeMs;
    uint32_t drawCalls;
    uint32_t triangles;
    uint32_t objectsRendered;
    uint32_t objectsCulled;
    double memoryMB;
};

class Profiler {
public:
    static Profiler& instance();

    void begin_frame();
    void end_frame();
    void record_draw_calls(uint32_t count);
    void record_triangles(uint32_t count);
    void record_culled(uint32_t count);

    std::vector<FrameData> get_frames(size_t count = 60) const;
    void reset();

    double get_avg_fps() const;
    double get_avg_frame_time() const;

private:
    Profiler() = default;
    std::vector<FrameData> frames_;
    std::chrono::high_resolution_clock::time_point frame_start_;
    FrameData current_{};
};

} // namespace gdo::core::profiler
