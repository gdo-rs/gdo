
#[derive(Debug, Clone)]
pub struct CompressionResult {
    pub original_size: usize,
    pub compressed_size: usize,
    pub ratio: f64,
    pub algorithm: String,
}

/// Compress level data using simple RLE + dictionary
pub fn compress_level_data(data: &[u8]) -> CompressionResult {
    if data.is_empty() {
        return CompressionResult {
            original_size: 0,
            compressed_size: 0,
            ratio: 1.0,
            algorithm: "none".to_string(),
        };
    }

    // Simple RLE compression
    let mut compressed = Vec::new();
    let mut i = 0;
    while i < data.len() {
        let byte = data[i];
        let mut count = 1;
        while i + count < data.len() && data[i + count] == byte && count < 255 {
            count += 1;
        }
        if count > 3 {
            compressed.push(0xFF);
            compressed.push(byte);
            compressed.push(count as u8);
            i += count;
        } else {
            compressed.push(byte);
            i += 1;
        }
    }

    let ratio = if !data.is_empty() {
        compressed.len() as f64 / data.len() as f64
    } else {
        1.0
    };

    CompressionResult {
        original_size: data.len(),
        compressed_size: compressed.len(),
        ratio,
        algorithm: "rle".to_string(),
    }
}
