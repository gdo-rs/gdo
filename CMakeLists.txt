cmake_minimum_required(VERSION 3.20)
project(gdo VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Options
option(GDO_BUILD_MOD "Build Geode mod" ON)
option(GDO_BUILD_CLI "Build CLI tool" ON)
option(GDO_BUILD_TESTS "Build tests" ON)
option(GDO_USE_RUST "Use Rust core" ON)

# CMake modules
list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake/modules")

# Find Geode SDK
if(GDO_BUILD_MOD)
    find_package(Geode QUIET)
    if(NOT Geode_FOUND)
        message(WARNING "Geode SDK not found - skipping mod build")
        set(GDO_BUILD_MOD OFF)
    endif()
endif()

# Common library
add_library(gdo_common STATIC
    src/common/config/config.cpp
    src/common/logging/logger.cpp
    src/common/math/math_utils.cpp
    src/common/serialization/serializer.cpp
    src/common/utils/string_utils.cpp
)
target_include_directories(gdo_common PUBLIC src)

# Core library
add_library(gdo_core STATIC
    src/core/analysis/level_analyzer.cpp
    src/core/analysis/gmd_parser.cpp
    src/core/optimizer/optimizer_pass.cpp
    src/core/profiler/profiler.cpp
    src/core/scheduler/task_scheduler.cpp
)
target_link_libraries(gdo_core PUBLIC gdo_common)

# Rust core (if enabled)
if(GDO_USE_RUST)
    # Determine Rust target triple based on platform
    if(CMAKE_SYSTEM_NAME STREQUAL "Android")
        set(RUST_TARGET "aarch64-linux-android")
    elseif(CMAKE_SYSTEM_NAME STREQUAL "Darwin")
        if(CMAKE_SYSTEM_PROCESSOR STREQUAL "arm64")
            set(RUST_TARGET "aarch64-apple-darwin")
        else()
            set(RUST_TARGET "x86_64-apple-darwin")
        endif()
    elseif(CMAKE_SYSTEM_NAME STREQUAL "Windows")
        set(RUST_TARGET "x86_64-pc-windows-msvc")
    else()
        set(RUST_TARGET "x86_64-unknown-linux-gnu")
    endif()
    # Build Rust library
    add_custom_target(gdo_rust ALL
        COMMAND cargo build --release --manifest-path ${CMAKE_CURRENT_SOURCE_DIR}/Cargo.toml
        WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
        COMMENT "Building Rust core"
    )
    # Link Rust static library
    target_link_libraries(gdo_core PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/target/release/libgdo_core.a
    )
endif()

# Geode mod
if(GDO_BUILD_MOD)
    geode_add_mod(gdo_mod
        SOURCES
            src/mod/mod.cpp
            src/mod/hooks/render/render_hooks.cpp
            src/mod/hooks/physics/physics_hooks.cpp
            src/mod/hooks/memory/memory_hooks.cpp
            src/mod/hooks/level/level_hooks.cpp
            src/mod/hooks/ui/ui_hooks.cpp
            src/mod/features/render/batching/batch_renderer.cpp
            src/mod/features/render/culling/frustum_culler.cpp
            src/mod/features/render/shaders/shader_optimizer.cpp
            src/mod/features/render/atlasing/texture_atlas.cpp
            src/mod/features/physics/collision/collision_optimizer.cpp
            src/mod/features/physics/update/update_optimizer.cpp
            src/mod/features/physics/simulation/simulation_optimizer.cpp
            src/mod/features/memory/pools/pool_manager.cpp
            src/mod/features/memory/streaming/resource_streamer.cpp
            src/mod/features/memory/gc/gc_optimizer.cpp
            src/mod/features/level/cleanup/unused_remover.cpp
            src/mod/features/level/compression/level_compressor.cpp
            src/mod/features/level/validation/level_validator.cpp
            src/mod/settings/settings.cpp
        RESOURCES
            assets/
        OUTPUT_NAME org.gdo
    )
    target_link_libraries(gdo_mod PRIVATE gdo_core)
endif()

# CLI tool
if(GDO_BUILD_CLI)
    add_executable(gdo-cli
        src/cli/main.cpp
        src/cli/core/cli_core.cpp
        src/cli/commands/optimize/optimize_command.cpp
        src/cli/commands/analyze/analyze_command.cpp
        src/cli/commands/validate/validate_command.cpp
        src/cli/commands/compress/compress_command.cpp
        src/cli/commands/benchmark/benchmark_command.cpp
    )
    target_link_libraries(gdo-cli PRIVATE gdo_core)
endif()

# Tests
if(GDO_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
