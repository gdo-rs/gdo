
#[derive(Debug, Clone)]
pub struct MemoryPoolConfig {
    pub pool_size: usize,
    pub block_size: usize,
    pub growth_factor: f64,
}

#[derive(Debug, Clone)]
pub struct MemoryOptimizationResult {
    pub original_allocations: usize,
    pub pooled_allocations: usize,
    pub memory_saved_bytes: usize,
    pub fragmentation_reduced: f64,
}

/// Calculate optimal memory pool configuration
pub fn optimize_memory_pools(
    allocation_sizes: &[usize],
    pool_configs: &[MemoryPoolConfig],
) -> MemoryOptimizationResult {
    let total_allocs = allocation_sizes.len();
    let mut pooled = 0;
    let mut saved = 0;

    for &size in allocation_sizes {
        for config in pool_configs {
            if size <= config.block_size {
                pooled += 1;
                saved += config.block_size - size;
                break;
            }
        }
    }

    let fragmentation = if total_allocs > 0 {
        (pooled as f64 / total_allocs as f64) * 100.0
    } else {
        0.0
    };

    MemoryOptimizationResult {
        original_allocations: total_allocs,
        pooled_allocations: pooled,
        memory_saved_bytes: saved,
        fragmentation_reduced: fragmentation,
    }
}
