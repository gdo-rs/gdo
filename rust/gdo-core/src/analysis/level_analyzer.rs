
/// Represents a Geometry Dash level object
#[derive(Debug, Clone)]
pub struct LevelObject {
    pub id: u32,
    pub x: f64,
    pub y: f64,
    pub rotation: f64,
    pub scale_x: f64,
    pub scale_y: f64,
    pub z_order: i32,
    pub group_id: u32,
    pub color_id: u32,
    pub extra: String,
}

/// Level analysis result
#[derive(Debug, Clone)]
pub struct LevelAnalysis {
    pub total_objects: usize,
    pub unique_object_types: usize,
    pub unused_groups: Vec<u32>,
    pub duplicate_objects: Vec<usize>,
    pub optimization_potential: f64,
    pub estimated_size_reduction: usize,
}

/// Analyze a level for optimization opportunities
pub fn analyze_level(objects: &[LevelObject]) -> LevelAnalysis {
    use std::collections::HashSet;

    let mut unique_types = HashSet::new();
    let mut group_usage = HashSet::new();
    let mut positions = HashSet::new();
    let mut duplicates = Vec::new();

    for (i, obj) in objects.iter().enumerate() {
        unique_types.insert(obj.id);
        if obj.group_id != 0 {
            group_usage.insert(obj.group_id);
        }

        let pos_key = ((obj.x * 1000.0) as i64, (obj.y * 1000.0) as i64);
        if !positions.insert(pos_key) {
            duplicates.push(i);
        }
    }

    // Find unused groups (groups referenced but no objects use them)
    let all_groups: HashSet<u32> = (1..=1000).collect();
    let unused_groups: Vec<u32> = all_groups.difference(&group_usage).copied().collect();

    let optimization_potential = if objects.is_empty() {
        0.0
    } else {
        (duplicates.len() as f64 / objects.len() as f64) * 100.0
    };

    LevelAnalysis {
        total_objects: objects.len(),
        unique_object_types: unique_types.len(),
        unused_groups,
        duplicate_objects: duplicates.clone(),
        optimization_potential,
        estimated_size_reduction: duplicates.len() * 64, // rough estimate
    }
}
