#pragma once
#include <string>
#include <GLES2/gl2.h>

class Texture {
public:
    Texture();
    ~Texture();

    void LoadFromFile(const std::string& filepath);
    void Bind(int unit = 0);

    GLuint GetID() const { return id_; }
    int GetWidth() const { return width_; }
    int GetHeight() const { return height_; }

private:
    GLuint id_ = 0;
    int width_ = 0;
    int height_ = 0;

    // Simplest BMP loader - no compression, 24/32 bit
    bool LoadBMP(const std::string& filepath);
};
