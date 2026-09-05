#!/bin/bash
# Author  : Sylvain Deguire (VA2OPS)
# Date    : May 2026
# Purpose : Build QtMercury out-of-source

set -e
SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
BUILD_DIR="${SCRIPT_DIR}/../../QtMercury-build"

mkdir -p "$BUILD_DIR"
cd "$BUILD_DIR"
qmake "$SCRIPT_DIR/QtMercury.pro"
make -j$(nproc)
echo "Build OK: $BUILD_DIR/QtMercury"
