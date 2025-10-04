#pragma once

#include <vector>
#include <glad/glad.h>
#include <glm/glm.hpp>
#include "../external/FastNoiseLite.h"

struct Vertex {
    glm::vec3 Position;
    glm::vec3 Normal;
    glm::vec2 TexCoords;
};

class Terrain {
public:
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
    unsigned int VAO, VBO, EBO;
    
    int width, height;
    float scale;
    float heightScale;
    
    Terrain(int width, int height, float scale = 1.0f, float heightScale = 10.0f);
    ~Terrain();
    
    void generateTerrain(int seed = 1337);
    void setupMesh();
    void render();
    void cleanup();
    
private:
    FastNoiseLite noise;
    float getHeight(int x, int z);
    glm::vec3 calculateNormal(int x, int z);
};
