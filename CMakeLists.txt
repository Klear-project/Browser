cmake_minimum_required(VERSION 3.16)
project(KlearBrowser VERSION 1.0.0 LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O3 -march=native")

# Include directories
include_directories(${CMAKE_SOURCE_DIR}/include)
include_directories(${CMAKE_SOURCE_DIR}/third_party/blink/public)
include_directories(${CMAKE_SOURCE_DIR}/third_party/blink/Source)

# Find required packages
find_package(Threads REQUIRED)
find_package(X11 REQUIRED)
find_package(OpenGL QUIET)
find_package(GTK3 QUIET)

# Optional: Find Vulkan for better graphics performance
find_package(Vulkan QUIET)

# Source files
set(BROWSER_SOURCES
    src/main.cpp
    src/browser_window.cpp
    src/blink_controller.cpp
    src/navigation_manager.cpp
    src/tab_manager.cpp
    src/ui_manager.cpp
)

set(BROWSER_HEADERS
    include/browser_window.h
    include/blink_controller.h
    include/navigation_manager.h
    include/tab_manager.h
    include/ui_manager.h
)

# Create executable
add_executable(klear-browser ${BROWSER_SOURCES} ${BROWSER_HEADERS})

# Link libraries
target_link_libraries(klear-browser
    PRIVATE
    Threads::Threads
    X11::X11
)

if(OpenGL_FOUND)
    target_link_libraries(klear-browser PRIVATE OpenGL::GL)
endif()

if(GTK3_FOUND)
    include_directories(${GTK3_INCLUDE_DIRS})
    target_link_libraries(klear-browser PRIVATE ${GTK3_LIBRARIES})
endif()

if(Vulkan_FOUND)
    include_directories(${Vulkan_INCLUDE_DIRS})
    target_link_libraries(klear-browser PRIVATE ${Vulkan_LIBRARIES})
    target_compile_definitions(klear-browser PRIVATE ENABLE_VULKAN)
endif()

# Compiler optimizations for speed
if(MSVC)
    target_compile_options(klear-browser PRIVATE /O2 /arch:AVX2)
else()
    target_compile_options(klear-browser PRIVATE -O3 -march=native -flto)
endif()

# Strip binary for faster loading
if(NOT MSVC AND NOT APPLE)
    add_custom_command(TARGET klear-browser POST_BUILD
        COMMAND ${CMAKE_STRIP} $<TARGET_FILE:klear-browser>
        COMMENT "Stripping binary for performance"
    )
endif()

# Installation
install(TARGETS klear-browser DESTINATION bin)
