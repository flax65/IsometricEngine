#define GL_GLEXT_PROTOTYPES
#include <GL/gl.h>
#include "renderer/Texture.h"
#include <fstream>
#include <cstring>
#include <stdexcept>
#include <vector>

Texture::Texture() {}
Texture::~Texture() {
    if (id_) {
        glDeleteTextures(1, &id_);
    }
}

void Texture::Bind(int unit) {
    glActiveTexture(GL_TEXTURE0 + unit);
    glBindTexture(GL_TEXTURE_2D, id_);
}

bool Texture::LoadBMP(const std::string& filepath) {
    FILE* file = fopen(filepath.c_str(), "rb");
    if (!file) {
        return false;
    }

    uint8_t header[54];
    fread(header, 1, 54, file);

    if (header[0] != 'B' || header[1] != 'M') {
        fclose(file);
        return false;
    }

    int width = *reinterpret_cast<int32_t*>(&header[18]);
    int height = *reinterpret_cast<int32_t*>(&header[22]);
    int bitsPerPixel = *reinterpret_cast<int16_t*>(&header[28]);
    int dataOffset = *reinterpret_cast<int32_t*>(&header[10]);

    if (bitsPerPixel != 24 && bitsPerPixel != 32) {
        fclose(file);
        return false;
    }

    size_t pixelDataSize = (dataOffset - 54);
    std::vector<uint8_t> pixelData(pixelDataSize);
    fread(pixelData.data(), 1, pixelDataSize, file);
    fclose(file);

    glGenTextures(1, &id_);
    glBindTexture(GL_TEXTURE_2D, id_);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0,
                 GL_BGR_EXT, GL_UNSIGNED_BYTE, pixelData.data());

    glGenerateMipmap(GL_TEXTURE_2D);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    width_ = width;
    height_ = height;

    return true;
}

void Texture::LoadFromFile(const std::string& filepath) {
    if (!LoadBMP(filepath)) {
        throw std::runtime_error("Failed to load texture: " + filepath);
    }
}
