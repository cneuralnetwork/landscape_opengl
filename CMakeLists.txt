cmake_minimum_required(VERSION 3.16)
project(ProceduralLandscape)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find packages using PkgConfig
find_package(PkgConfig REQUIRED)
pkg_check_modules(GL REQUIRED gl)

# Include directories
include_directories(${CMAKE_SOURCE_DIR}/include)
include_directories(${CMAKE_SOURCE_DIR}/external)

# Add executable for console demo
add_executable(${PROJECT_NAME}_demo
    src/terrain_demo.cpp
)

# Link libraries
target_link_libraries(${PROJECT_NAME}_demo 
    ${CMAKE_DL_LIBS}
)

# Copy shaders and textures to build directory
file(COPY ${CMAKE_SOURCE_DIR}/shaders DESTINATION ${CMAKE_BINARY_DIR})
file(COPY ${CMAKE_SOURCE_DIR}/textures DESTINATION ${CMAKE_BINARY_DIR})