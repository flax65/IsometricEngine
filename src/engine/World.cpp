#include "engine/World.h"
#include "renderer/Shader.h"
#include <glm/gtc/type_ptr.hpp>

World::World() {}

void World::Update(float deltaTime) {
    for (auto& we : floorEntities_) {
        we.entity->Update(deltaTime);
    }
    for (auto& we : cubeEntities_) {
        we.entity->Update(deltaTime);
    }
    for (auto& we : treeEntities_) {
        we.entity->Update(deltaTime);
    }
}

void World::Render(Shader* shader, const glm::mat4& cameraModel) {
    (void)cameraModel;
    
    auto renderEntities = [shader](auto& entities) {
        for (auto& we : entities) {
            // Set model matrix and color uniforms
            shader->SetMat4("uModel", glm::value_ptr(we.entity->GetRenderMatrix()));
            const glm::vec3& c = we.entity->GetColor();
            shader->SetVec3("uObjectColor", c.x, c.y, c.z);
            
            // Bind and draw
            we.mesh->Bind();
            we.mesh->Draw();
            we.mesh->Unbind();
        }
    };

    renderEntities(floorEntities_);
    renderEntities(cubeEntities_);
    renderEntities(treeEntities_);
}

Entity* World::AddFloor(std::unique_ptr<Mesh> mesh) {
    auto* entity = new Entity({0, -0.01f, 0}, {1, 1, 1});
    entity->SetColor(0.3f, 0.6f, 0.3f);
    floorEntities_.push_back({std::move(mesh), entity});
    return entity;
}

Entity* World::AddCube(float x, float y, float z, float w, float h, float d,
                       const std::vector<float>& verts, const std::vector<GLuint>& idx) {
    auto* entity = new Entity({x, y + h * 0.5f, z}, {w, h, d});
    cubeEntities_.push_back({std::make_unique<Mesh>(verts, idx), entity});
    return entity;
}

Entity* World::AddTree(float x, float y, float z,
                       const std::vector<float>& verts, const std::vector<GLuint>& idx) {
    auto* entity = new Entity({x, y, z}, {1, 1, 1});
    entity->SetColor(0.2f, 0.55f, 0.2f);
    treeEntities_.push_back({std::make_unique<Mesh>(verts, idx), entity});
    return entity;
}
