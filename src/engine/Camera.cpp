#include "engine/Camera.h"
#include <cmath>
#include <algorithm>

Camera::Camera(float width, float height) {
    SetAspectRatio(static_cast<float>(width) / height);
    SetIsometric(45.0f, 35.0f, 10.0f);
}

void Camera::SetIsometric(float azimuth, float elevation, float distance) {
    azimuth_ = azimuth;
    elevation_ = std::max(elevation, 1.0f);
    distance_ = std::max(distance, 1.0f);
    Update();
}

void Camera::Update() {
    // Convert spherical to cartesian for isometric position
    float azRad = azimuth_ * glm::pi<float>() / 180.0f;
    float elRad = elevation_ * glm::pi<float>() / 180.0f;

    cameraPos_.x = target_.x + distance_ * std::cos(elRad) * std::sin(azRad);
    cameraPos_.y = target_.y + distance_ * std::sin(elRad);
    cameraPos_.z = target_.z + distance_ * std::cos(elRad) * std::cos(azRad);

    // View matrix - isometric camera looking at origin
    viewMatrix_ = glm::lookAt(cameraPos_, target_, glm::vec3(0, 1, 0));

    // Update model matrix for isometric rendering
    modelMatrix_ = glm::mat4(1.0f);
}

glm::mat4 Camera::GetProjectionMatrix() const {
    float fovRad = fov_ * glm::pi<float>() / 180.0f;
    return glm::perspective(fovRad, aspectRatio_, near_, far_);
}

glm::mat4 Camera::GetViewMatrix() const {
    return viewMatrix_;
}
