#!/bin/bash

echo "=== Procedural Landscape Build Script ==="
echo

# Function to check if a command exists
command_exists() {
    command -v "$1" >/dev/null 2>&1
}

# Check for required tools
echo "Checking for required tools..."
if ! command_exists cmake; then
    echo "❌ CMake not found. Please install CMake."
    exit 1
fi

if ! command_exists make; then
    echo "❌ Make not found. Please install build tools."
    exit 1
fi

echo "✅ Build tools found"
echo

# Check for OpenGL dependencies
echo "Checking for OpenGL dependencies..."
if pkg-config --exists gl; then
    echo "✅ OpenGL found"
else
    echo "❌ OpenGL not found"
    echo "   On Ubuntu/Debian: sudo apt-get install libgl1-mesa-dev"
    echo "   On Fedora/RHEL: sudo dnf install mesa-libGL-dev"
fi

if pkg-config --exists glfw3; then
    echo "✅ GLFW3 found"
    FULL_BUILD=true
else
    echo "❌ GLFW3 not found"
    echo "   On Ubuntu/Debian: sudo apt-get install libglfw3-dev"
    echo "   On Fedora/RHEL: sudo dnf install glfw-devel"
    FULL_BUILD=false
fi

echo

# Create build directory
echo "Setting up build directory..."
mkdir -p build
cd build

# Configure project
echo "Configuring project..."
if [ "$FULL_BUILD" = true ]; then
    echo "Building full OpenGL version..."
    # Use the full CMakeLists.txt with GLFW
    cat > ../CMakeLists.txt << 'EOF'
cmake_minimum_required(VERSION 3.16)
project(ProceduralLandscape)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find packages
find_package(PkgConfig REQUIRED)
pkg_check_modules(GLFW REQUIRED glfw3)
pkg_check_modules(GL REQUIRED gl)

# Include directories
include_directories(${CMAKE_SOURCE_DIR}/include)
include_directories(${CMAKE_SOURCE_DIR}/external)

# Add executable
add_executable(${PROJECT_NAME}
    src/main.cpp
    src/Shader.cpp
    src/Terrain.cpp
    src/Camera.cpp
    src/Texture.cpp
    external/glad/glad.c
)

# Add demo executable
add_executable(${PROJECT_NAME}_demo
    src/terrain_demo.cpp
)

# Link libraries
target_link_libraries(${PROJECT_NAME} 
    ${GLFW_LIBRARIES}
    ${GL_LIBRARIES}
    ${CMAKE_DL_LIBS}
)

target_link_libraries(${PROJECT_NAME}_demo 
    ${CMAKE_DL_LIBS}
)

# Copy shaders and textures to build directory
file(COPY ${CMAKE_SOURCE_DIR}/shaders DESTINATION ${CMAKE_BINARY_DIR})
file(COPY ${CMAKE_SOURCE_DIR}/textures DESTINATION ${CMAKE_BINARY_DIR})
EOF
else
    echo "Building demo version only (missing GLFW)..."
    # Keep the existing demo-only CMakeLists.txt
fi

# Build
echo "Building..."
if cmake .. && make; then
    echo
    echo "✅ Build successful!"
    echo
    
    if [ "$FULL_BUILD" = true ]; then
        echo "Built executables:"
        echo "  - ProceduralLandscape (full OpenGL version)"
        echo "  - ProceduralLandscape_demo (console demo)"
        echo
        echo "To run the full version:"
        echo "  ./ProceduralLandscape"
        echo
    else
        echo "Built executable:"
        echo "  - ProceduralLandscape_demo (console demo)"
        echo
    fi
    
    echo "To run the demo:"
    echo "  ./ProceduralLandscape_demo"
    echo
    echo "The demo will generate:"
    echo "  - terrain_heightmap.txt (ASCII visualization)"
    echo "  - terrain_mesh.obj (3D mesh for Blender/etc)"
    
else
    echo "❌ Build failed!"
    exit 1
fi
