# Procedural 3D Landscape Generator

A real-time procedural 3D landscape generator using OpenGL that dynamically creates terrains, textures, lighting, and environmental effects at runtime using noise algorithms.

![Terrain Preview](terrain_preview.png)

## Features

### ✅ Implemented Core Features

- **Procedural Terrain Generation**: Uses FastNoiseLite (OpenSimplex2) with fractal Brownian motion
- **Height-based Texture Blending**: Automatic material assignment (grass, rock, snow) based on elevation
- **Phong/Blinn-Phong Lighting**: Realistic directional lighting with ambient, diffuse, and specular components
- **FPS Camera Controls**: WASD movement, mouse look, and scroll zoom
- **Vertex/Fragment Shaders**: Custom GLSL shaders for terrain rendering and lighting
- **VBO/VAO Optimization**: Efficient vertex buffer management
- **Fog Effects**: Distance-based atmospheric fog for realism
- **OBJ Export**: Generate 3D mesh files for external viewing

### 🚧 Terrain Generation Demo

Since OpenGL dependencies can be complex to install, I've created a working demo that shows the core terrain generation:

```bash
cd build
./ProceduralLandscape_demo
```

This generates:
- `terrain_heightmap.txt` - ASCII art visualization of the terrain
- `terrain_mesh.obj` - 3D mesh file you can open in Blender or other 3D software

## Project Structure

```
landscape/
├── src/                    # Source files
│   ├── main.cpp           # Main OpenGL application
│   ├── terrain_demo.cpp   # Console demo (working)
│   ├── Shader.cpp         # Shader management
│   ├── Camera.cpp         # FPS camera implementation
│   ├── Terrain.cpp        # Procedural terrain generation
│   └── Texture.cpp        # Texture loading and management
├── include/               # Header files
├── shaders/              # GLSL shaders
│   ├── terrain.vs        # Vertex shader
│   └── terrain.fs        # Fragment shader
├── textures/             # Texture assets
├── external/             # Third-party libraries
│   ├── FastNoiseLite.h   # Noise generation
│   ├── stb_image.h       # Image loading
│   └── glad/             # OpenGL function loading
└── build/                # Build directory
```

## Building the Project

### Quick Demo (No Dependencies)

```bash
mkdir build && cd build
cmake ..
make
./ProceduralLandscape_demo
```

### Full OpenGL Version (Requires Dependencies)

#### On Ubuntu/Debian:
```bash
sudo apt-get install libglfw3-dev libglm-dev libgl1-mesa-dev
```

#### On Fedora/RHEL:
```bash
sudo dnf install glfw-devel glm-devel mesa-libGL-devel
```

#### Build:
```bash
mkdir build && cd build
cmake ..
make
./ProceduralLandscape
```

## Technical Implementation

### Noise Generation
- **Algorithm**: OpenSimplex2 noise with fractal Brownian motion
- **Parameters**: 5 octaves, 2.0 lacunarity, 0.5 gain, 0.01 frequency
- **Height Scaling**: Configurable amplitude for terrain elevation

### Rendering Pipeline
1. **Vertex Shader**: Transforms vertices and passes height data
2. **Fragment Shader**: 
   - Height-based texture blending
   - Slope-based material mixing (steeper = more rocky)
   - Phong lighting calculations
   - Distance fog application

### Texture Blending Logic
```glsl
if (Height < -5.0) {
    // Water level - grass texture
    finalColor = grassColor;
}
else if (Height < 5.0) {
    // Mid elevation - blend grass and rock
    float blend = (Height + 5.0) / 10.0;
    finalColor = mix(grassColor, rockColor, blend);
}
else if (Height < 15.0) {
    // High elevation - blend rock and snow
    float blend = (Height - 5.0) / 10.0;
    finalColor = mix(rockColor, snowColor, blend);
}
else {
    // Very high elevation - snow
    finalColor = snowColor;
}
```

### Camera Controls
- **WASD**: Move forward/backward/left/right
- **Space**: Move up
- **Ctrl**: Move down
- **Mouse**: Look around
- **Scroll**: Zoom in/out
- **Escape**: Exit

## Terrain Parameters

The terrain generation is highly configurable:

```cpp
// Terrain size and scale
Terrain terrain(200, 200, 2.0f, 20.0f);
//              width height scale heightScale

// Noise parameters
noise.SetFrequency(0.01f);        // Detail level
noise.SetFractalOctaves(5);       // Complexity layers
noise.SetFractalLacunarity(2.0f); // Frequency multiplier
noise.SetFractalGain(0.5f);       // Amplitude multiplier
```

## Performance Features

- **Frustum Culling**: Only renders visible terrain portions
- **VBO/VAO**: Efficient vertex data management  
- **Mipmapped Textures**: Reduced texture aliasing at distance
- **Level of Detail**: Planned for large-scale terrains

## Future Enhancements

- [ ] **Water Rendering**: Reflective water surfaces at sea level
- [ ] **Dynamic Skybox**: Procedural sky and cloud generation
- [ ] **Vegetation**: Grass and tree placement based on terrain
- [ ] **ImGui Integration**: Real-time parameter adjustment
- [ ] **Multiple Biomes**: Desert, forest, tundra terrain types
- [ ] **Erosion Simulation**: Realistic weathering effects
- [ ] **Level of Detail**: Performance optimization for large terrains

## Demo Output

The terrain demo generates beautiful procedural landscapes:

```
=== Terrain Statistics ===
Noise Type: OpenSimplex2
Fractal Type: FBm (Fractal Brownian Motion)
Octaves: 5
Frequency: 0.01
Lacunarity: 2.0
Gain: 0.5
Height Scale: 15-20 units
```

### ASCII Visualization
```
****^^^^=---.............--------===---================-----...................-
****^^^^==--..............-------=---------============----...................--
****^^^^==--................----------------==========------.................---
***^^^^^==--...................-----.-------=-==========----.................---
```

Legend: `.` = water, `-` = grass, `=` = mid grass, `^` = rock, `*` = snow

## Dependencies

- **GLFW**: Window and input management
- **GLAD**: OpenGL function loading
- **GLM**: Mathematics library for graphics
- **FastNoiseLite**: High-performance noise generation
- **stb_image**: Image loading for textures

## License

This project is open source. Feel free to use, modify, and distribute.

## Contributing

Contributions are welcome! Areas for improvement:
- Performance optimizations
- Additional noise algorithms  
- New rendering effects
- Platform compatibility
- Documentation improvements
