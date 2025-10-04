#include "Terrain.h"
#include <iostream>

Terrain::Terrain(int width, int height, float scale, float heightScale) 
    : width(width), height(height), scale(scale), heightScale(heightScale) {
    
    // Initialize noise generator
    noise.SetNoiseType(FastNoiseLite::NoiseType_OpenSimplex2);
    noise.SetFrequency(0.01f);
    noise.SetFractalType(FastNoiseLite::FractalType_FBm);
    noise.SetFractalOctaves(5);
    noise.SetFractalLacunarity(2.0f);
    noise.SetFractalGain(0.5f);
}

Terrain::~Terrain() {
    cleanup();
}

void Terrain::generateTerrain(int seed) {
    noise.SetSeed(seed);
    
    vertices.clear();
    indices.clear();
    
    // Generate vertices
    for (int z = 0; z < height; z++) {
        for (int x = 0; x < width; x++) {
            Vertex vertex;
            
            // Position
            vertex.Position.x = (x - width / 2) * scale;
            vertex.Position.z = (z - height / 2) * scale;
            vertex.Position.y = getHeight(x, z);
            
            // Normal (calculated using neighboring points)
            vertex.Normal = calculateNormal(x, z);
            
            // Texture coordinates
            vertex.TexCoords.x = (float)x / (width - 1);
            vertex.TexCoords.y = (float)z / (height - 1);
            
            vertices.push_back(vertex);
        }
    }
    
    // Generate indices for triangles
    for (int z = 0; z < height - 1; z++) {
        for (int x = 0; x < width - 1; x++) {
            int topLeft = z * width + x;
            int topRight = topLeft + 1;
            int bottomLeft = (z + 1) * width + x;
            int bottomRight = bottomLeft + 1;
            
            // First triangle
            indices.push_back(topLeft);
            indices.push_back(bottomLeft);
            indices.push_back(topRight);
            
            // Second triangle
            indices.push_back(topRight);
            indices.push_back(bottomLeft);
            indices.push_back(bottomRight);
        }
    }
    
    std::cout << "Generated terrain with " << vertices.size() << " vertices and " 
              << indices.size() / 3 << " triangles" << std::endl;
}

void Terrain::setupMesh() {
    // Create buffers/arrays
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);
    
    // Load data into vertex buffers
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), &vertices[0], GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), &indices[0], GL_STATIC_DRAW);

    // Set the vertex attribute pointers
    // Vertex Positions
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);
    
    // Vertex Normals
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, Normal));
    
    // Vertex Texture Coords
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, TexCoords));

    glBindVertexArray(0);
}

void Terrain::render() {
    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, indices.size(), GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}

void Terrain::cleanup() {
    if (VAO != 0) {
        glDeleteVertexArrays(1, &VAO);
        glDeleteBuffers(1, &VBO);
        glDeleteBuffers(1, &EBO);
        VAO = VBO = EBO = 0;
    }
}

float Terrain::getHeight(int x, int z) {
    float worldX = (x - width / 2) * scale;
    float worldZ = (z - height / 2) * scale;
    
    // Get noise value and scale it
    float noiseValue = noise.GetNoise(worldX, worldZ);
    return noiseValue * heightScale;
}

glm::vec3 Terrain::calculateNormal(int x, int z) {
    // Get heights of neighboring points
    float hL = (x > 0) ? getHeight(x - 1, z) : getHeight(x, z);
    float hR = (x < width - 1) ? getHeight(x + 1, z) : getHeight(x, z);
    float hD = (z > 0) ? getHeight(x, z - 1) : getHeight(x, z);
    float hU = (z < height - 1) ? getHeight(x, z + 1) : getHeight(x, z);
    
    // Calculate normal using cross product of tangent vectors
    glm::vec3 normal;
    normal.x = hL - hR;
    normal.y = 2.0f * scale;
    normal.z = hD - hU;
    
    return glm::normalize(normal);
}
