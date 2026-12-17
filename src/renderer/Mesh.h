#pragma once
#define GL_GLEXT_PROTOTYPES
#include <GL/gl.h>
#include <vector>

class Mesh {
public:
    Mesh();
    Mesh(const std::vector<float>& vertices, const std::vector<GLuint>& indices);
    ~Mesh();

    void Draw() const;
    void Bind() const;
    void Unbind() const;

    GLuint GetVAO() const { return vao_; }
    GLuint GetVBO() const { return vbo_; }
    GLuint GetEBO() const { return ebo_; }
    GLuint GetIndexCount() const { return indexCount_; }

private:
    GLuint vao_ = 0;
    GLuint vbo_ = 0;
    GLuint ebo_ = 0;
    GLuint indexCount_ = 0;
};
