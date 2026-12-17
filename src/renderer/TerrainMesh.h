#pragma once
#define GL_GLEXT_PROTOTYPES
#include <GL/gl.h>
#include <vector>

// Dedicated mesh for terrain: vertex layout = pos(3) + normal(3) + color(3) = 9 floats
class TerrainMesh {
public:
    TerrainMesh();
    ~TerrainMesh();

    TerrainMesh(const std::vector<float>& vertices, const std::vector<GLuint>& indices);

    void Draw() const;
    void Bind() const;
    void Unbind() const;

    GLuint GetIndexCount() const { return indexCount_; }

private:
    GLuint vao_ = 0;
    GLuint vbo_ = 0;
    GLuint ebo_ = 0;
    GLuint indexCount_ = 0;
};
