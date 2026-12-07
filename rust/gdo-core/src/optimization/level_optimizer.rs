use crate::analysis::LevelObject;

#[derive(Debug, Clone)]
pub struct LevelOptimizationResult {
    pub original_object_count: usize,
    pub optimized_object_count: usize,
    pub objects_removed: usize,
    pub size_reduction_bytes: usize,
    pub compression_ratio: f64,
}

/// Optimize a level by removing unused objects and compressing
pub fn optimize_level(objects: &[LevelObject]) -> (Vec<LevelObject>, LevelOptimizationResult) {
    // Remove duplicate objects (same position)
    let mut seen_positions = std::collections::HashSet::new();
    let mut optimized = Vec::new();
    let mut removed = 0;

    for obj in objects {
        let pos_key = ((obj.x * 1000.0) as i64, (obj.y * 1000.0) as i64, obj.id);
        if seen_positions.insert(pos_key) {
            optimized.push(obj.clone());
        } else {
            removed += 1;
        }
    }

    // Remove objects with zero scale (invisible)
    let before = optimized.len();
    optimized.retain(|o| o.scale_x != 0.0 && o.scale_y != 0.0);
    removed += before - optimized.len();

    let size_reduction = removed * 64;
    let compression_ratio = if !objects.is_empty() {
        optimized.len() as f64 / objects.len() as f64
    } else {
        1.0
    };

    let result = LevelOptimizationResult {
        original_object_count: objects.len(),
        optimized_object_count: optimized.len(),
        objects_removed: removed,
        size_reduction_bytes: size_reduction,
        compression_ratio,
    };

    (optimized, result)
}
