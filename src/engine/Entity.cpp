#include "engine/Entity.h"
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

Entity::Entity() {}

Entity::Entity(const glm::vec3& position, const glm::vec3& scale)
    : position_(position), scale_(scale) {}

void Entity::Update(float deltaTime) {
    animTime_ += deltaTime * animSpeed_;
}

void Entity::Render(void* shader, const glm::mat4& modelMatrix) {
    (void)shader;
    (void)modelMatrix;
}

glm::mat4 Entity::GetRenderMatrix() const {
    glm::mat4 matrix = glm::mat4(1.0f);
    matrix = glm::translate(matrix, position_);
    matrix = glm::scale(matrix, scale_);
    return matrix;
}
