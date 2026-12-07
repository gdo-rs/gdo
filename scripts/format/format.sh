#!/bin/bash
set -e
find src -name '*.cpp' -o -name '*.h' | xargs clang-format -i
cargo fmt
echo "Formatting complete!"
