# GDO Architecture

## Layers
1. **Common** (src/common/) - Shared utilities
2. **Core Engine** (src/core/) - Optimization engine
3. **Platform** - Geode mod (src/mod/) + CLI (src/cli/)

## Rust Integration
Core algorithms in Rust, FFI bridge via cbindgen/bindgen.
