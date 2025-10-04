#include "Texture.h"
#define STB_IMAGE_IMPLEMENTATION
#include "../external/stb_image.h"
#include <iostream>

Texture::Texture() : ID(0), width(0), height(0), nrChannels(0) {
}

Texture::~Texture() {
    cleanup();
}

bool Texture::loadFromFile(const std::string& path, bool gamma) {
    this->path = path;
    
    glGenTextures(1, &ID);
    
    // Load image data
    stbi_set_flip_vertically_on_load(true);
    unsigned char* data = stbi_load(path.c_str(), &width, &height, &nrChannels, 0);
    
    if (data) {
        GLenum format;
        if (nrChannels == 1)
            format = GL_RED;
        else if (nrChannels == 3)
            format = GL_RGB;
        else if (nrChannels == 4)
            format = GL_RGBA;
        else {
            std::cout << "Unsupported number of channels: " << nrChannels << std::endl;
            stbi_image_free(data);
            return false;
        }

        glBindTexture(GL_TEXTURE_2D, ID);
        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
        
        // Set texture wrapping parameters
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        
        // Set texture filtering parameters
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        
        // Generate mipmaps
        glGenerateMipmap(GL_TEXTURE_2D);
        
        stbi_image_free(data);
        
        std::cout << "Loaded texture: " << path << " (" << width << "x" << height 
                  << ", " << nrChannels << " channels)" << std::endl;
        return true;
    }
    else {
        std::cout << "Failed to load texture: " << path << std::endl;
        std::cout << "STB Error: " << stbi_failure_reason() << std::endl;
        
        // Create a simple colored texture as fallback
        unsigned char fallbackData[3] = {128, 128, 128}; // Gray color
        glBindTexture(GL_TEXTURE_2D, ID);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, 1, 1, 0, GL_RGB, GL_UNSIGNED_BYTE, fallbackData);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        
        width = height = 1;
        nrChannels = 3;
        
        return false;
    }
}

void Texture::bind(unsigned int unit) {
    glActiveTexture(GL_TEXTURE0 + unit);
    glBindTexture(GL_TEXTURE_2D, ID);
}

void Texture::cleanup() {
    if (ID != 0) {
        glDeleteTextures(1, &ID);
        ID = 0;
    }
}
