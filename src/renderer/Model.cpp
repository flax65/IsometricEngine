#include "renderer/Model.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <stdexcept>
#include <algorithm>
#include <glm/gtc/matrix_transform.hpp>

Model::Model() {}

void Model::LoadFromFile(const std::string& filepath) {
    std::ifstream file(filepath);
    if (!file.is_open()) {
        throw std::runtime_error("Failed to load model: " + filepath);
    }

    std::vector<VertexData> vertices;
    std::vector<GLuint> indices;
    std::string line;

    while (std::getline(file, line)) {
        std::istringstream iss(line);
        std::string prefix;
        iss >> prefix;

        if (prefix == "v") {
            glm::vec3 v;
            iss >> v.x >> v.y >> v.z;
            vertices.push_back({v.x, v.y, v.z, 0, 0, 0, 1.0f});
        } else if (prefix == "vn") {
            glm::vec3 n;
            iss >> n.x >> n.y >> n.z;
            if (!vertices.empty()) {
                vertices.back().nx = n.x;
                vertices.back().ny = n.y;
                vertices.back().nz = n.z;
            }
        } else if (prefix == "f") {
            std::vector<VertexData> faceVerts;
            std::string token;
            while (iss >> token) {
                std::replace(token.begin(), token.end(), '/', ' ');
                std::istringstream tokenStream(token);
                std::string vstr;
                if (std::getline(tokenStream, vstr, ' ')) {
                    size_t idx = std::stoul(vstr) - 1;
                    if (idx < vertices.size()) {
                        faceVerts.push_back(vertices[idx]);
                    }
                }
            }

            for (size_t i = 1; i + 1 < faceVerts.size(); i++) {
                indices.push_back(static_cast<GLuint>(vertices.size()));
                indices.push_back(static_cast<GLuint>(vertices.size() + 1));
                indices.push_back(static_cast<GLuint>(vertices.size() + 2));
                vertices.push_back(faceVerts[0]);
                vertices.push_back(faceVerts[i]);
                vertices.push_back(faceVerts[i + 1]);
            }
        }
    }

    std::vector<float> flatVertices;
    for (auto& v : vertices) {
        flatVertices.push_back(v.x);
        flatVertices.push_back(v.y);
        flatVertices.push_back(v.z);
        flatVertices.push_back(v.nx);
        flatVertices.push_back(v.ny);
        flatVertices.push_back(v.nz);
        flatVertices.push_back(v.diffuse);
    }

    if (!flatVertices.empty() && !indices.empty()) {
        meshes_.clear();
        meshes_.push_back(std::make_unique<Mesh>(flatVertices, indices));
    }
}

glm::mat4 Model::GetTransformMatrix() const {
    glm::mat4 matrix = glm::mat4(1.0f);
    matrix = glm::translate(matrix, position_);
    matrix *= RotateMat(rotation_);
    matrix = glm::scale(matrix, scale_);
    return matrix;
}

glm::mat4 Model::RotateMat(const glm::vec3& euler) {
    float cx = cosf(euler.x), sx = sinf(euler.x);
    float cy = cosf(euler.y), sy = sinf(euler.y);
    float cz = cosf(euler.z), sz = sinf(euler.z);

    return glm::mat4(
        cy * cz, sx * sy * cz - cx * sz, cx * sy * cz + sx * sz, 0,
        cy * sz, sx * sy * sz + cx * cz, cx * sy * sz - sx * cz, 0,
        -sy,     sx * cy,                cx * cy,                0,
        0,       0,                      0,                      1
    );
}

void Model::Draw() const {
    for (auto& mesh : meshes_) {
        mesh->Draw();
    }
}
