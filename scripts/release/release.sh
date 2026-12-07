#!/bin/bash
set -e
VERSION=$(grep '"version"' gdo.mod.json | head -1 | sed 's/.*: "\(.*\)".*/\1/')
echo "Releasing GDO v$VERSION"
cargo build --release
mkdir -p dist/releases
tar -czf "dist/releases/gdo-$VERSION.tar.gz" target/release/gdo-cli
echo "Release v$VERSION complete!"
