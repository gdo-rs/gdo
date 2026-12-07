pub mod analysis;
pub mod compression;
pub mod math;
pub mod optimization;

pub use analysis::*;
pub use compression::*;
pub use math::*;
pub use optimization::*;

/// GDO core version
pub const VERSION: &str = "1.0.0";

/// Initialize GDO core (call once at startup)
pub fn init() {
    eprintln!("GDO core v{} initialized", VERSION);
}
