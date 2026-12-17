#pragma once
#include <string>
#include <vector>
#include <memory>
#include <glm/glm.hpp>
#include "renderer/Mesh.h"

class Model {
public:
    Model();
    Model(const std::string& objFile);

    void LoadFromFile(const std::string& filepath);
    void Draw() const;

    const glm::vec3& GetPosition() const { return position_; }
    void SetPosition(const glm::vec3& pos) { position_ = pos; }

    const glm::vec3& GetRotation() const { return rotation_; }
    void SetRotation(const glm::vec3& rot) { rotation_ = rot; }

    const glm::vec3& GetScale() const { return scale_; }
    void SetScale(const glm::vec3& s) { scale_ = s; }

    glm::mat4 GetTransformMatrix() const;
    static glm::mat4 RotateMat(const glm::vec3& euler);

private:
    std::vector<std::unique_ptr<Mesh>> meshes_;
    glm::vec3 position_ = {0, 0, 0};
    glm::vec3 rotation_ = {0, 0, 0};
    glm::vec3 scale_ = {1, 1, 1};

    struct VertexData {
        float x, y, z;      // position
        float nx, ny, nz;   // normal
        float diffuse;      // diffuse factor
    };

    void AddMesh(std::vector<VertexData>& vertices, std::vector<GLuint>& indices);
};
