#pragma once
#include "engine/Entity.h"
#include "renderer/Mesh.h"
#include "renderer/Shader.h"
#include <memory>
#include <vector>
#include <glm/glm.hpp>

class World {
public:
    World();

    void Update(float deltaTime);
    void Render(Shader* shader, const glm::mat4& cameraModel);

    // Add entities
    Entity* AddFloor(std::unique_ptr<Mesh> mesh);
    Entity* AddCube(float x, float y, float z, float w, float h, float d,
                    const std::vector<float>& verts, const std::vector<GLuint>& idx);
    Entity* AddTree(float x, float y, float z,
                    const std::vector<float>& verts, const std::vector<GLuint>& idx);

private:
    struct WorldEntity {
        std::unique_ptr<Mesh> mesh;
        Entity* entity;
    };
    
    std::vector<WorldEntity> floorEntities_;
    std::vector<WorldEntity> cubeEntities_;
    std::vector<WorldEntity> treeEntities_;
};
