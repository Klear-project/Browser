#!/bin/bash

# Quick build and run script
# Usage: ./scripts/run.sh [URL]

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_DIR="$(dirname "$SCRIPT_DIR")"
BUILD_DIR="$PROJECT_DIR/build"

# Build if not already built or if source files are newer
if [ ! -f "$BUILD_DIR/klear-browser" ] || [ -z "$(find $PROJECT_DIR/src -newer $BUILD_DIR/klear-browser 2>/dev/null)" ]; then
    echo "Building Klear Browser..."
    "$SCRIPT_DIR/build.sh" || exit 1
fi

# Run browser with optional URL
if [ -n "$1" ]; then
    "$BUILD_DIR/klear-browser" "$1"
else
    "$BUILD_DIR/klear-browser"
fi
