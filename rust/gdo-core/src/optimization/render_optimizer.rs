
#[derive(Debug, Clone)]
pub struct RenderBatch {
    pub shader_id: u32,
    pub texture_id: u32,
    pub objects: Vec<usize>,
    pub vertex_count: usize,
}

#[derive(Debug, Clone)]
pub struct RenderOptimizationResult {
    pub original_draw_calls: u32,
    pub optimized_draw_calls: u32,
    pub batches_created: usize,
    pub vertices_merged: usize,
    pub reduction_percent: f64,
}

/// Batch objects by shader and texture to minimize draw calls
pub fn optimize_render_batches(
    objects: &[(u32, u32, usize)], // (shader_id, texture_id, vertex_count)
) -> RenderOptimizationResult {
    use std::collections::BTreeMap;

    let original_dc = objects.len() as u32;
    let mut batches: BTreeMap<(u32, u32), RenderBatch> = BTreeMap::new();

    for (i, &(shader, texture, verts)) in objects.iter().enumerate() {
        let key = (shader, texture);
        let batch = batches.entry(key).or_insert_with(|| RenderBatch {
            shader_id: shader,
            texture_id: texture,
            objects: Vec::new(),
            vertex_count: 0,
        });
        batch.objects.push(i);
        batch.vertex_count += verts;
    }

    let optimized_dc = batches.len() as u32;
    let vertices_merged: usize = batches.values().map(|b| b.vertex_count).sum();
    let reduction = if original_dc > 0 {
        ((original_dc - optimized_dc) as f64 / original_dc as f64) * 100.0
    } else {
        0.0
    };

    RenderOptimizationResult {
        original_draw_calls: original_dc,
        optimized_draw_calls: optimized_dc,
        batches_created: batches.len(),
        vertices_merged,
        reduction_percent: reduction,
    }
}
