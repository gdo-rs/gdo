
#[derive(Debug, Clone)]
pub struct FrameMetrics {
    pub frame_time_ms: f64,
    pub draw_calls: u32,
    pub triangles: u32,
    pub objects_rendered: u32,
    pub objects_culled: u32,
    pub memory_mb: f64,
}

#[derive(Debug, Clone)]
pub struct PerformanceReport {
    pub avg_frame_time: f64,
    pub avg_fps: f64,
    pub max_frame_time: f64,
    pub min_frame_time: f64,
    pub total_draw_calls: u64,
    pub total_triangles: u64,
    pub cull_ratio: f64,
    pub recommendations: Vec<String>,
}

pub fn analyze_performance(frames: &[FrameMetrics]) -> PerformanceReport {
    if frames.is_empty() {
        return PerformanceReport {
            avg_frame_time: 0.0,
            avg_fps: 0.0,
            max_frame_time: 0.0,
            min_frame_time: 0.0,
            total_draw_calls: 0,
            total_triangles: 0,
            cull_ratio: 0.0,
            recommendations: vec!["No frame data collected".to_string()],
        };
    }

    let sum: f64 = frames.iter().map(|f| f.frame_time_ms).sum();
    let avg = sum / frames.len() as f64;
    let max = frames.iter().map(|f| f.frame_time_ms).fold(f64::MIN, f64::max);
    let min = frames.iter().map(|f| f.frame_time_ms).fold(f64::MAX, f64::min);
    let total_dc: u64 = frames.iter().map(|f| f.draw_calls as u64).sum();
    let total_tri: u64 = frames.iter().map(|f| f.triangles as u64).sum();
    let total_rendered: u64 = frames.iter().map(|f| f.objects_rendered as u64).sum();
    let total_culled: u64 = frames.iter().map(|f| f.objects_culled as u64).sum();
    let cull_ratio = if total_rendered + total_culled > 0 {
        total_culled as f64 / (total_rendered + total_culled) as f64
    } else {
        0.0
    };

    let mut recommendations = Vec::new();
    if avg > 16.67 {
        recommendations.push("Frame time exceeds 60 FPS budget; consider render optimization".to_string());
    }
    if total_dc as f64 / frames.len() as f64 > 500.0 {
        recommendations.push("High draw call count; enable batching".to_string());
    }
    if cull_ratio < 0.3 {
        recommendations.push("Low cull ratio; improve frustum culling".to_string());
    }

    PerformanceReport {
        avg_frame_time: avg,
        avg_fps: if avg > 0.0 { 1000.0 / avg } else { 0.0 },
        max_frame_time: max,
        min_frame_time: min,
        total_draw_calls: total_dc,
        total_triangles: total_tri,
        cull_ratio,
        recommendations,
    }
}
