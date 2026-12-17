#define GL_GLEXT_PROTOTYPES
#include <GL/gl.h>
#include "renderer/Mesh.h"
#include <stdexcept>

Mesh::Mesh() {}

Mesh::~Mesh() {}

Mesh::Mesh(const std::vector<float>& vertices, const std::vector<GLuint>& indices)
    : indexCount_(static_cast<GLuint>(indices.size())) {

    glGenVertexArrays(1, &vao_);
    glGenBuffers(1, &vbo_);
    glGenBuffers(1, &ebo_);

    glBindVertexArray(vao_);

    glBindBuffer(GL_ARRAY_BUFFER, vbo_);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);

    // Position attributes (3 floats per vertex)
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 7, nullptr);

    // Normal attributes (3 floats per vertex)
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 7,
                        reinterpret_cast<void*>(sizeof(float) * 3));

    // Color attributes (1 float per vertex - diffuse intensity)
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 1, GL_FLOAT, GL_FALSE, sizeof(float) * 7,
                        reinterpret_cast<void*>(sizeof(float) * 6));

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo_);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(GLuint), indices.data(), GL_STATIC_DRAW);

    glBindVertexArray(0);
}

void Mesh::Draw() const {
    glDrawElements(GL_TRIANGLES, indexCount_, GL_UNSIGNED_INT, nullptr);
}

void Mesh::Bind() const {
    glBindVertexArray(vao_);
}

void Mesh::Unbind() const {
    glBindVertexArray(0);
}
