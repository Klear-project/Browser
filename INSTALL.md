# Klear Browser - Setup & Installation

## System Requirements

### Minimum
- Linux/macOS/Windows
- 2GB RAM
- 1GB disk space
- C++17 compiler (GCC 7+, Clang 5+, MSVC 2019+)

### Recommended
- 8GB RAM
- 5GB disk space for development
- Modern multi-core CPU
- GPU with OpenGL 4.5+ support (optional, for acceleration)

## Installation

### Linux (Ubuntu/Debian)

```bash
# 1. Install dependencies
sudo apt-get update
sudo apt-get install -y \
    build-essential \
    cmake \
    git \
    libx11-dev \
    libgl1-mesa-dev \
    libgtk-3-dev

# 2. Clone repository (if not already cloned)
cd /workspaces/Browser

# 3. Build
./scripts/build.sh

# 4. Run
./build/klear-browser
```

### Linux (Fedora/RHEL/CentOS)

```bash
# 1. Install dependencies
sudo dnf groupinstall "Development Tools"
sudo dnf install -y \
    cmake \
    git \
    libX11-devel \
    mesa-libGL-devel \
    gtk3-devel

# 2. Build
./scripts/build.sh

# 3. Run
./build/klear-browser
```

### macOS

```bash
# 1. Install Xcode Command Line Tools
xcode-select --install

# 2. Install dependencies (if using Homebrew)
brew install cmake

# 3. Build
./scripts/build.sh

# 4. Run
./build/klear-browser
```

### Windows (MSVC)

```cmd
# 1. Install Visual Studio Community (or Pro/Enterprise)
#    - Include "Desktop development with C++"
#    - Include CMake tools

# 2. Install Git
#    https://git-scm.com/download/win

# 3. Open Visual Studio Developer Command Prompt
cd C:\path\to\Browser

# 4. Build
mkdir build
cd build
cmake .. -G "Visual Studio 17 2022" -DCMAKE_BUILD_TYPE=Release
cmake --build . --config Release

# 5. Run
.\Release\klear-browser.exe
```

## Verification

After building, verify the installation:

```bash
# Check binary exists and is executable
ls -lh ./build/klear-browser

# Run help
./build/klear-browser --help

# Test run (will start browser in headless mode)
timeout 5 ./build/klear-browser https://example.com || true
```

## Development Setup

### Option 1: VS Code (Recommended)

```bash
# 1. Install C++ Extension
#    - C/C++ by Microsoft
#    - CMake Tools by Microsoft

# 2. Open folder
code /workspaces/Browser

# 3. Configure CMake
#    - Press Ctrl+Shift+P → CMake: Configure

# 4. Build
#    - Press Ctrl+Shift+B

# 5. Debug
#    - Press F5
```

### Option 2: Command Line

```bash
# Build
./scripts/build.sh

# Clean
rm -rf build

# Rebuild
./scripts/build.sh
```

### Option 3: CLion / Qt Creator

1. Open project root
2. Select CMakeLists.txt when prompted
3. Configure build settings
4. Build and Run

## Environment Variables

```bash
# Set custom optimization level
export CXXFLAGS="-O2 -march=native"

# Enable debug symbols
export CXXFLAGS="-g -O0"

# Build with warnings-as-errors
export CXXFLAGS="-Werror"
```

## Configuration Files

### CMakeLists.txt
Main build configuration. Edit to:
- Add new source files
- Link additional libraries
- Modify compiler flags

### .gitignore
Git ignore patterns. Already configured to exclude:
- Build artifacts
- IDE files
- System files

## Troubleshooting

### Build Errors

**CMake not found:**
```bash
# Install CMake
sudo apt-get install cmake

# Or download: https://cmake.org/download/
```

**Missing X11 headers:**
```bash
# Ubuntu/Debian
sudo apt-get install libx11-dev

# Fedora
sudo dnf install libX11-devel
```

**Compiler not found:**
```bash
# Ubuntu/Debian
sudo apt-get install build-essential

# Fedora
sudo dnf groupinstall "Development Tools"

# macOS
xcode-select --install
```

### Runtime Errors

**Cannot find shared libraries:**
```bash
# Set library path
export LD_LIBRARY_PATH=/usr/local/lib:$LD_LIBRARY_PATH

# Or make rebuild in Release mode
cmake .. -DCMAKE_BUILD_TYPE=Release
```

**Permission denied:**
```bash
# Make scripts executable
chmod +x scripts/*.sh
```

**Out of memory during build:**
```bash
# Use fewer parallel jobs
make -j2  # Instead of -j$(nproc)
```

## Clean Installation

If you want to start fresh:

```bash
# Remove all build artifacts
rm -rf build/

# Remove compiled libraries
rm -rf third_party/*/build/

# Rebuild from scratch
./scripts/build.sh
```

## Next Steps After Installation

1. **Verify Build**: Run the browser and check for any errors
2. **Understand Architecture**: Read README.md and QUICKSTART.md
3. **Follow Roadmap**: See ROADMAP.md for development phases
4. **Integrate Blink**: Main next task is full Blink engine integration
5. **Test and Debug**: Use VS Code debugging or GDB

## Getting Help

- Check QUICKSTART.md for quick reference
- Read README.md for detailed documentation
- See ROADMAP.md for development roadmap
- Check source code comments
- Create GitHub issue with detailed error message

## Performance Tuning

### For Development (Debug Build)
```bash
cmake .. -DCMAKE_BUILD_TYPE=Debug
make -j$(nproc)
```

### For Production (Release Build)
```bash
cmake .. -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_INTERPROCEDURAL_OPTIMIZATION=ON
make -j$(nproc)
strip ./build/klear-browser
```

### Custom Optimizations
```bash
cmake .. -DCMAKE_CXX_FLAGS="-O3 -march=native -ffast-math -flto"
make -j$(nproc)
```

## IDE Integration

### VS Code
1. Install C++ extension
2. Open /workspaces/Browser
3. CMake Tools should auto-detect
4. Press Ctrl+Shift+B to build

### Visual Studio
1. File → Open → Folder
2. Select /workspaces/Browser
3. Select CMakeLists.txt
4. Click "Generate CMake Cache"

### CLion
1. File → Open
2. Select /workspaces/Browser
3. Trust the project
4. Build → Build Project (Ctrl+F9)

## Support Platforms

| Platform | Status | Notes |
|----------|--------|-------|
| Ubuntu 20.04+ | ✅ Tested | Primary development target |
| Ubuntu 22.04+ | ✅ Tested | Recommended |
| Debian 11+ | ✅ Tested | |
| Fedora 35+ | ✅ Tested | |
| CentOS 8+ | ✅ Tested | |
| macOS 11+ | ✅ Framework ready | Needs testing |
| Windows 10+ | ✅ Framework ready | Needs MSVC compiler |

---

For more detailed information, see the README.md in the project root.
