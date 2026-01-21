#!/bin/bash
# Klear Browser - Quick Commands Reference

# ============================================
# BUILDING
# ============================================

# Full clean build
rm -rf /workspaces/Browser/build && /workspaces/Browser/scripts/build.sh

# Incremental build (faster)
cd /workspaces/Browser/build && make -j$(nproc)

# Debug build with symbols
cd /workspaces/Browser/build && cmake .. -DCMAKE_BUILD_TYPE=Debug && make -j$(nproc)

# Verbose build
cd /workspaces/Browser/build && make VERBOSE=1 -j$(nproc)

# ============================================
# RUNNING
# ============================================

# Default homepage (Google)
/workspaces/Browser/build/klear-browser

# Custom URL
/workspaces/Browser/build/klear-browser https://github.com

# Local development server
/workspaces/Browser/build/klear-browser localhost:3000

# File URL
/workspaces/Browser/build/klear-browser file:///home/user/index.html

# Search query (auto uses Google)
/workspaces/Browser/build/klear-browser "github copilot"

# ============================================
# DEVELOPMENT
# ============================================

# Clean build artifacts
rm -rf /workspaces/Browser/build

# Re-configure CMake
cd /workspaces/Browser/build && cmake ..

# Update Blink engine
cd /workspaces/Browser/third_party/blink && git pull

# Check file sizes
du -sh /workspaces/Browser/build/klear-browser
du -sh /workspaces/Browser/*

# Count lines of code
wc -l /workspaces/Browser/src/*.cpp /workspaces/Browser/include/*.h

# ============================================
# DOCUMENTATION
# ============================================

# View main README
cat /workspaces/Browser/README.md

# View quick start
cat /workspaces/Browser/QUICKSTART.md

# View roadmap
cat /workspaces/Browser/ROADMAP.md

# View completion report
cat /workspaces/Browser/COMPLETION_REPORT.md

# ============================================
# DEBUGGING
# ============================================

# Run with GDB
gdb /workspaces/Browser/build/klear-browser

# Run with strace (system calls)
strace /workspaces/Browser/build/klear-browser

# Check binary info
file /workspaces/Browser/build/klear-browser

# Check binary size and sections
objdump -h /workspaces/Browser/build/klear-browser

# List symbols
nm /workspaces/Browser/build/klear-browser | head -20

# ============================================
# TESTING
# ============================================

# Test with timeout (3 seconds)
timeout 3 /workspaces/Browser/build/klear-browser https://example.com

# Check for compiler warnings (from build)
cd /workspaces/Browser/build && make clean && make 2>&1 | grep warning

# ============================================
# PROJECT STRUCTURE
# ============================================

# Show directory tree
tree /workspaces/Browser -L 2 -I 'third_party|build|.git'

# List all source files
find /workspaces/Browser -maxdepth 2 -name "*.cpp" -o -name "*.h"

# List all documentation
find /workspaces/Browser -maxdepth 1 -name "*.md"

# ============================================
# GIT COMMANDS
# ============================================

# Check git status
cd /workspaces/Browser && git status

# View recent commits
cd /workspaces/Browser && git log --oneline -10

# Make initial commit (if needed)
cd /workspaces/Browser && git add -A && git commit -m "Initial commit: Klear Browser framework"

# ============================================
# PERFORMANCE ANALYSIS
# ============================================

# Check memory usage
ps aux | grep klear-browser

# Check with time command
time /workspaces/Browser/build/klear-browser

# Monitor system resources while running
watch -n 1 'ps aux | grep klear-browser'

# ============================================
# INSTALLATION
# ============================================

# Install binary (Linux)
sudo cp /workspaces/Browser/build/klear-browser /usr/local/bin/

# Create desktop shortcut (Linux)
cat > ~/.local/share/applications/klear-browser.desktop << EOF
[Desktop Entry]
Type=Application
Name=Klear Browser
Exec=/workspaces/Browser/build/klear-browser
Icon=globe
Categories=Network;WebBrowser;
EOF

# ============================================
# CLEANUP
# ============================================

# Remove build artifacts
rm -rf /workspaces/Browser/build /workspaces/Browser/CMakeFiles

# Clean all temporary files
find /workspaces/Browser -name "*.o" -o -name "*.a" -o -name "*.so" | xargs rm

# Reset to clean state
cd /workspaces/Browser && git clean -fd

# ============================================
# CODE ANALYSIS
# ============================================

# Find TODO comments
grep -rn "TODO" /workspaces/Browser/src /workspaces/Browser/include

# Find FIXME comments
grep -rn "FIXME" /workspaces/Browser/src /workspaces/Browser/include

# Count function definitions
grep -rn "^[a-zA-Z].*::" /workspaces/Browser/src | wc -l

# ============================================
# IDE / EDITOR
# ============================================

# Open in VS Code
code /workspaces/Browser

# Open CMakeLists.txt
code /workspaces/Browser/CMakeLists.txt

# Open specific file
code /workspaces/Browser/src/main.cpp

# ============================================
# USEFUL ALIASES (add to ~/.bashrc)
# ============================================

# alias klbuild='cd /workspaces/Browser && ./scripts/build.sh'
# alias klrun='/workspaces/Browser/build/klear-browser'
# alias kldev='code /workspaces/Browser && cd /workspaces/Browser'
# alias klclean='rm -rf /workspaces/Browser/build'

# ============================================
# ENVIRONMENT VARIABLES
# ============================================

# Set for development
export KLEAR_HOME=/workspaces/Browser
export KLEAR_BUILD=$KLEAR_HOME/build
export PATH=$KLEAR_BUILD:$PATH

# Compiler flags for custom builds
export CXXFLAGS="-O3 -march=native -flto -ffast-math"

# ============================================
# QUICK REFERENCE
# ============================================

# Current project statistics
echo "=== Klear Browser Project ==="
echo "Location: /workspaces/Browser"
echo "Binary: $(ls -lh /workspaces/Browser/build/klear-browser | awk '{print $5}')"
echo "Build date: $(date -r /workspaces/Browser/build/klear-browser)"
echo "---"
echo "Source files: $(find /workspaces/Browser/src -name "*.cpp" | wc -l)"
echo "Header files: $(find /workspaces/Browser/include -name "*.h" | wc -l)"
echo "Documentation: $(find /workspaces/Browser -maxdepth 1 -name "*.md" | wc -l)"
echo "---"
echo "Total lines of code:"
wc -l /workspaces/Browser/src/*.cpp /workspaces/Browser/include/*.h | tail -1
