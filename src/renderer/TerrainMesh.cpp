#define GL_GLEXT_PROTOTYPES
#include <GL/gl.h>
#include "renderer/TerrainMesh.h"

TerrainMesh::TerrainMesh() {}

TerrainMesh::~TerrainMesh() {
    if (vao_) glDeleteVertexArrays(1, &vao_);
    if (vbo_) glDeleteBuffers(1, &vbo_);
    if (ebo_) glDeleteBuffers(1, &ebo_);
}

TerrainMesh::TerrainMesh(const std::vector<float>& vertices, const std::vector<GLuint>& indices)
    : indexCount_(static_cast<GLuint>(indices.size())) {

    glGenVertexArrays(1, &vao_);
    glGenBuffers(1, &vbo_);
    glGenBuffers(1, &ebo_);

    glBindVertexArray(vao_);

    glBindBuffer(GL_ARRAY_BUFFER, vbo_);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);

    // Stride = 9 floats: pos(3) normal(3) color(3)
    const int stride = sizeof(float) * 9;

    // position
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, (void*)0);

    // normal
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride, (void*)(sizeof(float) * 3));

    // color
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, stride, (void*)(sizeof(float) * 6));

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo_);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(GLuint), indices.data(), GL_STATIC_DRAW);

    glBindVertexArray(0);
}

void TerrainMesh::Draw() const {
    glDrawElements(GL_TRIANGLES, indexCount_, GL_UNSIGNED_INT, nullptr);
}

void TerrainMesh::Bind() const {
    glBindVertexArray(vao_);
}

void TerrainMesh::Unbind() const {
    glBindVertexArray(0);
}
