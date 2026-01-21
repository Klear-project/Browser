#!/bin/bash

# Klear Browser Build Script
# This script builds the Klear Browser with optimal performance settings

set -e

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
SRC_DIR="$(dirname "$SCRIPT_DIR")"
BUILD_DIR="$SRC_DIR/build"

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

echo -e "${YELLOW}Klear Browser Build Script${NC}"
echo "================================"

# Check for required tools
echo -e "${YELLOW}Checking dependencies...${NC}"

if ! command -v cmake &> /dev/null; then
    echo -e "${RED}Error: CMake not found. Install with: sudo apt-get install cmake${NC}"
    exit 1
fi

if ! command -v g++ &> /dev/null && ! command -v clang++ &> /dev/null; then
    echo -e "${RED}Error: C++ compiler not found. Install with: sudo apt-get install build-essential${NC}"
    exit 1
fi

# Create build directory
echo -e "${YELLOW}Setting up build environment...${NC}"
mkdir -p "$BUILD_DIR"
cd "$BUILD_DIR"

# Configure from parent directory
cd "$SRC_DIR"

# Configure build with optimizations
echo -e "${YELLOW}Configuring CMake...${NC}"
cd "$BUILD_DIR"
cmake "$SRC_DIR" \
    -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_CXX_FLAGS="-O3 -march=native -flto -ffast-math" \
    -DCMAKE_INTERPROCEDURAL_OPTIMIZATION=ON

# Build
echo -e "${YELLOW}Building Klear Browser...${NC}"
make -j$(nproc)

# Check if build was successful
if [ -f "$BUILD_DIR/klear-browser" ]; then
    echo -e "${GREEN}✓ Build successful!${NC}"
    echo -e "${GREEN}Binary location: $BUILD_DIR/klear-browser${NC}"
    echo -e ""
    echo -e "${YELLOW}To run the browser:${NC}"
    echo -e "  $BUILD_DIR/klear-browser [URL]"
    echo -e ""
    echo -e "${YELLOW}Examples:${NC}"
    echo -e "  $BUILD_DIR/klear-browser"
    echo -e "  $BUILD_DIR/klear-browser https://github.com"
    echo -e "  $BUILD_DIR/klear-browser localhost:3000"
else
    echo -e "${RED}✗ Build failed!${NC}"
    exit 1
fi
