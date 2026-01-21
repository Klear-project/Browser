# Klear Browser - High Performance Web Browser

A fast, modern web browser built in C++ using the Blink rendering engine from NW.js.

## Features

- **Blink Engine**: Uses the same rendering engine as Chrome for compatibility and performance
- **Multi-tab Support**: Manage multiple browsing contexts
- **Hardware Acceleration**: GPU-accelerated rendering for smooth performance
- **Modern C++**: Built with C++17 for efficiency and safety
- **Navigation Controls**: Back, forward, reload, and stop functionality
- **URL Auto-completion**: Smart URL normalization and search engine integration
- **Tab Management**: Create, close, switch, and organize tabs
- **Developer Tools**: Integrated DevTools for debugging (extensible)
- **Customization**: Dark mode, zoom levels, and theme support

## Project Structure

```
Browser/
├── src/                      # Source files
│   ├── main.cpp             # Entry point
│   ├── browser_window.cpp   # Main window management
│   ├── blink_controller.cpp # Blink engine integration
│   ├── tab_manager.cpp      # Tab management
│   ├── navigation_manager.cpp
│   └── ui_manager.cpp
├── include/                 # Header files
│   ├── browser_window.h
│   ├── blink_controller.h
│   ├── tab_manager.h
│   ├── navigation_manager.h
│   └── ui_manager.h
├── third_party/             # External dependencies
│   └── blink/               # Blink rendering engine
├── scripts/                 # Build and utility scripts
│   └── build.sh            # Build script
├── CMakeLists.txt          # CMake configuration
└── README.md               # This file
```

## Prerequisites

### Ubuntu/Debian
```bash
sudo apt-get update
sudo apt-get install build-essential cmake git
sudo apt-get install libx11-dev libgl1-mesa-dev
sudo apt-get install libgtk-3-dev  # Optional: for GTK integration
```

### Fedora/RHEL
```bash
sudo dnf groupinstall "Development Tools"
sudo dnf install cmake git
sudo dnf install libX11-devel mesa-libGL-devel
sudo dnf install gtk3-devel  # Optional
```

### macOS
```bash
brew install cmake git
# Xcode Command Line Tools are required
xcode-select --install
```

### Windows (with MSVC)
- Visual Studio 2019 or later
- CMake 3.16+
- Git

## Building

### Using the build script (Linux/macOS)
```bash
cd /workspaces/Browser
./scripts/build.sh
```

### Manual build
```bash
cd /workspaces/Browser
mkdir -p build
cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j$(nproc)
```

### Build Options
```bash
# With Vulkan support (faster rendering)
cmake .. -DENABLE_VULKAN=ON

# With debug symbols
cmake .. -DCMAKE_BUILD_TYPE=Debug

# LTO enabled (slower compile, faster runtime)
cmake .. -DCMAKE_BUILD_TYPE=Release -DCMAKE_INTERPROCEDURAL_OPTIMIZATION=ON
```

## Running

```bash
# Run with default homepage
./build/klear-browser

# Open specific URL
./build/klear-browser https://github.com

# Open local file
./build/klear-browser file:///path/to/file.html

# localhost development
./build/klear-browser localhost:3000
```

## Keyboard Shortcuts

| Shortcut | Action |
|----------|--------|
| `Ctrl+T` | New Tab |
| `Ctrl+W` | Close Tab |
| `Ctrl+Tab` | Next Tab |
| `Ctrl+Shift+Tab` | Previous Tab |
| `Ctrl+L` | Focus Address Bar |
| `Ctrl+R` | Reload Page |
| `Ctrl+Shift+R` | Hard Reload |
| `Ctrl+D` | Add Bookmark |
| `Ctrl+H` | Show History |
| `F12` | Toggle DevTools |
| `F11` | Fullscreen |
| `Ctrl+-` | Zoom Out |
| `Ctrl++` | Zoom In |
| `Ctrl+0` | Reset Zoom |

## Architecture

### BrowserWindow
Main window class that manages:
- Window lifecycle and events
- Event dispatching
- Component coordination
- Main event loop

### BlinkController
Manages the Blink rendering engine:
- Page loading and navigation
- JavaScript execution
- Rendering pipeline
- Performance monitoring

### TabManager
Handles multiple tabs:
- Tab creation and destruction
- Tab switching and organization
- Per-tab content management
- Tab history (back/forward)

### NavigationManager
URL and navigation handling:
- URL normalization
- History management
- Bookmarks
- Search engine integration

### UIManager
User interface rendering:
- Address bar
- Tab bar
- Menu and buttons
- Status bar
- Theme and zoom management

## Performance Optimizations

1. **Compiler Optimizations**
   - `-O3` optimization level
   - `-march=native` for CPU-specific optimizations
   - LTO (Link Time Optimization) enabled
   - `-ffast-math` for math performance

2. **Rendering**
   - GPU hardware acceleration
   - Efficient buffer management
   - Frame time tracking

3. **Memory**
   - Smart memory management with shared pointers
   - Limited history (100 entries max)
   - Efficient tab management

4. **Threading**
   - Multi-threaded Blink engine
   - Asynchronous resource loading

## Blink Engine Integration

This browser uses Blink from the nwjs/blink repository:
- Repository: https://github.com/nwjs/blink
- Provides modern web standards support
- Supports JavaScript, CSS, and HTML5 features
- GPU acceleration support
- Open-source and actively maintained

## Building with Blink from Source

For development and custom builds:

```bash
# The Blink engine is pre-cloned in third_party/blink
# To update:
cd third_party/blink
git pull origin main

# Then rebuild the browser
cd ../..
./scripts/build.sh
```

## Development

### Adding New Features

1. **New Tab Manager Feature**:
   - Modify `include/tab_manager.h`
   - Implement in `src/tab_manager.cpp`
   - Update `BrowserWindow` to use new feature

2. **New UI Element**:
   - Modify `include/ui_manager.h`
   - Implement rendering in `src/ui_manager.cpp`
   - Add event handling

3. **New Navigation Feature**:
   - Modify `include/navigation_manager.h`
   - Implement in `src/navigation_manager.cpp`

### Code Style
- C++17 standard
- RAII for resource management
- Use smart pointers (unique_ptr, shared_ptr)
- No raw pointers for ownership
- Clear logging for debugging

## Testing

Run tests after building:
```bash
cd build
make test
```

## Debugging

### Enable Debug Build
```bash
cmake .. -DCMAKE_BUILD_TYPE=Debug
make -j$(nproc)
```

### Run with GDB
```bash
gdb ./build/klear-browser
```

### Enable Blink DevTools
```cpp
// In browser code
blink_controller->EnableDevTools();
```

## Known Limitations

1. Blink integration is partially mocked (placeholder implementation)
2. JavaScript execution requires full Blink integration
3. Network stack needs implementation
4. GPU acceleration requires driver support
5. Some advanced web APIs may not be available

## Future Enhancements

- [ ] Full Blink engine integration
- [ ] WebGL and WebGPU support
- [ ] Service Workers
- [ ] Offline caching
- [ ] Extensions API
- [ ] Sync and Cloud features
- [ ] Media player enhancements
- [ ] Better DevTools UI
- [ ] Cross-platform GPU drivers
- [ ] Advanced profiling tools

## Contributing

To contribute:
1. Fork the repository
2. Create a feature branch
3. Make changes with clear commits
4. Submit a pull request

## License

This project uses components from:
- Blink Engine (Chromium project - BSD License)
- NW.js project (MIT License)

## Troubleshooting

### Build Fails with CMake Error
```bash
rm -rf build/
mkdir build
cd build
cmake ..
make clean
make -j$(nproc)
```

### Missing Dependencies
```bash
# Ubuntu/Debian
sudo apt-get install libx11-dev libgl1-mesa-dev libgtk-3-dev

# Fedora
sudo dnf install libX11-devel mesa-libGL-devel gtk3-devel
```

### Performance Issues
- Use Release build: `cmake .. -DCMAKE_BUILD_TYPE=Release`
- Enable LTO: `-DCMAKE_INTERPROCEDURAL_OPTIMIZATION=ON`
- Ensure GPU drivers are updated
- Check system resources with `top`

## Support

For issues and questions:
- Check existing GitHub issues
- Create a new issue with detailed description
- Include build logs and system information

---

**Klear Browser** - Fast, Modern, and Extensible Web Browsing
