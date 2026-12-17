#pragma once
#include <glm/glm.hpp>

class Entity {
public:
    Entity();
    Entity(const glm::vec3& position, const glm::vec3& scale);

    void Update(float deltaTime);
    void Render(void* shader, const glm::mat4& modelMatrix);

    // Transform
    const glm::vec3& GetPosition() const { return position_; }
    void SetPosition(const glm::vec3& pos) { position_ = pos; }

    const glm::vec3& GetScale() const { return scale_; }
    void SetScale(const glm::vec3& s) { scale_ = s; }

    const glm::vec3& GetRotation() const { return rotation_; }
    void SetRotation(const glm::vec3& r) { rotation_ = r; }

    // Color
    const glm::vec3& GetColor() const { return color_; }
    void SetColor(float r, float g, float b) { color_ = {r, g, b}; }

    // Animation
    void SetAnimationSpeed(float speed) { animSpeed_ = speed; }
    float GetAnimSpeed() const { return animSpeed_; }

    // Model matrix - computed on demand
    glm::mat4 GetRenderMatrix() const;

protected:
    glm::vec3 position_ = {0, 0, 0};
    glm::vec3 rotation_ = {0, 0, 0};
    glm::vec3 scale_ = {1, 1, 1};
    glm::vec3 color_ = {1, 1, 1};
    float animSpeed_ = 0;
    float animTime_ = 0;
};
