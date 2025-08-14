#pragma once
#include <glad/glad.h>
#define STB_IMAGE_IMPLEMENTATION
#include "External/stb_image.h"
#include <iostream>


// -----------------------------------------------------------------------------
// Texture loader class
// -----------------------------------------------------------------------------
class Texture {
private:
    int width{}, height{}, nrChannels{};
    GLuint tex{};

public:
    Texture(const char* path) {
        unsigned char* data = stbi_load(path, &width, &height, &nrChannels, 0);
        if (!data) {
            std::cerr << "Failed to load texture: " << path << std::endl;
            return;
        }

        GLenum format = GL_RGB;
        if (nrChannels == 1)        format = GL_RED;
        else if (nrChannels == 3)   format = GL_RGB;
        else if (nrChannels == 4)   format = GL_RGBA;

        glGenTextures(1, &tex);
        glBindTexture(GL_TEXTURE_2D, tex);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);

        stbi_image_free(data);
    }

    ~Texture() {
        if (tex) glDeleteTextures(1, &tex);
    }

    void Bind(int unit = 0) const {
        glActiveTexture(GL_TEXTURE0 + unit);
        glBindTexture(GL_TEXTURE_2D, tex);
    }
};

