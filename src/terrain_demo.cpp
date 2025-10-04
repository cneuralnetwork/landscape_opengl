#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>
#include "../external/FastNoiseLite.h"

class TerrainGenerator {
public:
    FastNoiseLite noise;
    int width, height;
    float scale;
    float heightScale;
    
    TerrainGenerator(int w, int h, float s = 1.0f, float hs = 10.0f) 
        : width(w), height(h), scale(s), heightScale(hs) {
        
        // Initialize noise generator
        noise.SetNoiseType(FastNoiseLite::NoiseType_OpenSimplex2);
        noise.SetFrequency(0.01f);
        noise.SetFractalType(FastNoiseLite::FractalType_FBm);
        noise.SetFractalOctaves(5);
        noise.SetFractalLacunarity(2.0f);
        noise.SetFractalGain(0.5f);
        noise.SetSeed(1337);
    }
    
    float getHeight(int x, int z) {
        float worldX = (x - width / 2) * scale;
        float worldZ = (z - height / 2) * scale;
        
        // Get noise value and scale it
        float noiseValue = noise.GetNoise(worldX, worldZ);
        return noiseValue * heightScale;
    }
    
    void generateHeightmap(const std::string& filename) {
        std::ofstream file(filename);
        if (!file.is_open()) {
            std::cerr << "Failed to open file: " << filename << std::endl;
            return;
        }
        
        std::cout << "Generating " << width << "x" << height << " heightmap..." << std::endl;
        
        // Generate heights and find min/max for visualization
        std::vector<std::vector<float>> heights(height, std::vector<float>(width));
        float minHeight = std::numeric_limits<float>::max();
        float maxHeight = std::numeric_limits<float>::lowest();
        
        for (int z = 0; z < height; z++) {
            for (int x = 0; x < width; x++) {
                heights[z][x] = getHeight(x, z);
                minHeight = std::min(minHeight, heights[z][x]);
                maxHeight = std::max(maxHeight, heights[z][x]);
            }
        }
        
        std::cout << "Height range: " << minHeight << " to " << maxHeight << std::endl;
        
        // Write heightmap as ASCII art
        file << "Procedural Terrain Heightmap (" << width << "x" << height << ")\n";
        file << "Height range: " << minHeight << " to " << maxHeight << "\n";
        file << "Legend: . = water, - = grass, ^ = rock, * = snow\n\n";
        
        for (int z = 0; z < height; z++) {
            for (int x = 0; x < width; x++) {
                float h = heights[z][x];
                char symbol;
                
                if (h < -5.0f) symbol = '.';      // Water
                else if (h < 0.0f) symbol = '-';  // Grass (low)
                else if (h < 5.0f) symbol = '=';  // Grass (mid)
                else if (h < 10.0f) symbol = '^'; // Rock
                else symbol = '*';                // Snow
                
                file << symbol;
            }
            file << '\n';
        }
        
        file.close();
        std::cout << "Heightmap saved to: " << filename << std::endl;
    }
    
    void generateOBJ(const std::string& filename) {
        std::ofstream file(filename);
        if (!file.is_open()) {
            std::cerr << "Failed to open file: " << filename << std::endl;
            return;
        }
        
        std::cout << "Generating OBJ mesh..." << std::endl;
        
        file << "# Procedural Terrain OBJ\n";
        file << "# Generated with " << width << "x" << height << " vertices\n\n";
        
        // Generate vertices
        for (int z = 0; z < height; z++) {
            for (int x = 0; x < width; x++) {
                float worldX = (x - width / 2) * scale;
                float worldZ = (z - height / 2) * scale;
                float worldY = getHeight(x, z);
                
                file << "v " << worldX << " " << worldY << " " << worldZ << "\n";
            }
        }
        
        file << "\n# Texture coordinates\n";
        for (int z = 0; z < height; z++) {
            for (int x = 0; x < width; x++) {
                float u = (float)x / (width - 1);
                float v = (float)z / (height - 1);
                file << "vt " << u << " " << v << "\n";
            }
        }
        
        file << "\n# Faces\n";
        for (int z = 0; z < height - 1; z++) {
            for (int x = 0; x < width - 1; x++) {
                int topLeft = z * width + x + 1;      // +1 for OBJ 1-based indexing
                int topRight = topLeft + 1;
                int bottomLeft = (z + 1) * width + x + 1;
                int bottomRight = bottomLeft + 1;
                
                // Two triangles per quad
                file << "f " << topLeft << "/" << topLeft << " " 
                     << bottomLeft << "/" << bottomLeft << " " 
                     << topRight << "/" << topRight << "\n";
                
                file << "f " << topRight << "/" << topRight << " " 
                     << bottomLeft << "/" << bottomLeft << " " 
                     << bottomRight << "/" << bottomRight << "\n";
            }
        }
        
        file.close();
        std::cout << "OBJ mesh saved to: " << filename << std::endl;
        std::cout << "You can open this file in Blender or other 3D software to view the terrain!" << std::endl;
    }
};

int main() {
    std::cout << "=== Procedural Landscape Generator Demo ===" << std::endl;
    std::cout << "This demo generates procedural terrain using FastNoiseLite" << std::endl;
    std::cout << "and exports it as both ASCII art and OBJ mesh format." << std::endl << std::endl;
    
    // Create terrain generator
    TerrainGenerator terrain(80, 40, 2.0f, 20.0f);
    
    // Generate and save heightmap visualization
    terrain.generateHeightmap("terrain_heightmap.txt");
    std::cout << std::endl;
    
    // Generate a smaller, higher quality mesh for OBJ export
    TerrainGenerator meshTerrain(100, 100, 1.0f, 15.0f);
    meshTerrain.generateOBJ("terrain_mesh.obj");
    std::cout << std::endl;
    
    // Show some terrain statistics
    std::cout << "=== Terrain Statistics ===" << std::endl;
    std::cout << "Noise Type: OpenSimplex2" << std::endl;
    std::cout << "Fractal Type: FBm (Fractal Brownian Motion)" << std::endl;
    std::cout << "Octaves: 5" << std::endl;
    std::cout << "Frequency: 0.01" << std::endl;
    std::cout << "Lacunarity: 2.0" << std::endl;
    std::cout << "Gain: 0.5" << std::endl;
    std::cout << "Height Scale: 15-20 units" << std::endl;
    std::cout << std::endl;
    
    std::cout << "Demo completed! Check the generated files:" << std::endl;
    std::cout << "- terrain_heightmap.txt (ASCII visualization)" << std::endl;
    std::cout << "- terrain_mesh.obj (3D mesh for viewing in Blender/etc)" << std::endl;
    
    return 0;
}
