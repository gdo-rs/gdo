#[derive(Debug, Clone)]
pub struct TextureInfo {
    pub width: u32,
    pub height: u32,
    pub format: String,
    pub size_bytes: usize,
}

pub fn estimate_texture_memory(textures: &[TextureInfo]) -> usize {
    textures.iter().map(|t| t.size_bytes).sum()
}

pub fn recommend_atlas_size(textures: &[TextureInfo]) -> (u32, u32) {
    let total_area: u64 = textures.iter().map(|t| t.width as u64 * t.height as u64).sum();
    let side = (total_area as f64).sqrt().ceil() as u32;
    let side = side.next_power_of_two().max(256);
    (side, side)
}
