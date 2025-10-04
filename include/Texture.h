#pragma once

#include <string>
#include <glad/glad.h>

class Texture {
public:
    unsigned int ID;
    std::string type;
    std::string path;
    
    Texture();
    ~Texture();
    
    bool loadFromFile(const std::string& path, bool gamma = false);
    void bind(unsigned int unit = 0);
    void cleanup();
    
private:
    int width, height, nrChannels;
};
