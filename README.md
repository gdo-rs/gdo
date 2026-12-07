# GDO — Geometry Dash Optimizer

**org.gdo** v0.0.1-alpha by gdo-rs

**org.gdo** — Ultimate and definitive Geometry Dash optimizer.

## Overview

Geode mod for Geometry Dash 2.2091 (Windows, macOS, Android, iOS).

GDO is a comprehensive optimization suite for Geometry Dash, providing:
- **Runtime optimization** via Geode mod (render, physics, memory)
- **Level file optimization** via CLI tool (.gmd compression, cleanup, validation)
- **Cross-platform** support (Windows, macOS, Android, iOS, Linux)

## Architecture

- **C++** — Geode mod hooks, CLI tool, shared common utilities
- **Rust** — Core optimization algorithms, compression, math routines
- **FFI** — Zero-cost C++ ↔ Rust bridge via cbindgen/bindgen

## Building

### Prerequisites
- CMake 3.20+
- Rust (cargo) 1.70+
- Geode SDK 2.0.0+
- C++20 compiler

### Build Mod
```bash
mkdir build && cd build
cmake .. -DGDO_BUILD_MOD=ON
cmake --build .
```

### Build CLI
```bash
cargo build --release --bin gdo-cli
```

## License

MIT
