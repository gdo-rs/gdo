
#[derive(Debug, Clone)]
pub struct PhysicsBody {
    pub id: u32,
    pub x: f64,
    pub y: f64,
    pub vx: f64,
    pub vy: f64,
    pub mass: f64,
    pub is_static: bool,
    pub collision_group: u32,
}

#[derive(Debug, Clone)]
pub struct PhysicsOptimizationResult {
    pub bodies_processed: usize,
    pub static_bodies_skipped: usize,
    pub collision_pairs_reduced: usize,
    pub broad_phase_efficiency: f64,
}

/// Optimize physics update by skipping static bodies and using broad-phase culling
pub fn optimize_physics_update(bodies: &[PhysicsBody]) -> PhysicsOptimizationResult {
    let static_count = bodies.iter().filter(|b| b.is_static).count();
    let dynamic_count = bodies.len() - static_count;

    // Broad-phase: group by collision group to reduce pairs
    let mut groups = std::collections::HashMap::new();
    for body in bodies {
        groups.entry(body.collision_group).or_insert_with(Vec::new).push(body);
    }

    let total_pairs = dynamic_count * (dynamic_count - 1) / 2;
    let grouped_pairs: usize = groups.values()
        .map(|g| g.len() * (g.len().saturating_sub(1)) / 2)
        .sum();

    let reduction = if total_pairs > 0 {
        (total_pairs - grouped_pairs) as f64 / total_pairs as f64 * 100.0
    } else {
        0.0
    };

    PhysicsOptimizationResult {
        bodies_processed: bodies.len(),
        static_bodies_skipped: static_count,
        collision_pairs_reduced: total_pairs.saturating_sub(grouped_pairs),
        broad_phase_efficiency: reduction,
    }
}
