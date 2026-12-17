#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

class Camera {
public:
    Camera(float width, float height);

    // Isometric view setup
    void SetIsometric(float azimuth, float elevation, float distance);

    // Get projection/view matrices
    glm::mat4 GetProjectionMatrix() const;
    glm::mat4 GetViewMatrix() const;
    glm::mat4 GetModelMatrix() const { return modelMatrix_; }

    // Camera parameters
    glm::vec3 GetPosition() const { return cameraPos_; }
    float GetAzimuth() const { return azimuth_; }
    void SetAzimuth(float a) { azimuth_ = a; Update(); }
    float GetElevation() const { return elevation_; }
    void SetElevation(float e) { elevation_ = glm::clamp(e, 10.0f, 89.0f); Update(); }
    float GetDistance() const { return distance_; }
    void SetDistance(float d) { distance_ = glm::max(d, 1.0f); Update(); }

    void Update();
    void SetAspectRatio(float aspect) { aspectRatio_ = aspect; }

private:
    float azimuth_ = 45.0f;     // horizontal angle in degrees
    float elevation_ = 35.0f;   // vertical angle in degrees
    float distance_ = 10.0f;    // camera distance from target
    glm::vec3 target_ = {0, 0, 0};
    glm::vec3 cameraPos_ = {0, 0, 0};
    glm::mat4 viewMatrix_ = glm::mat4(1.0f);
    glm::mat4 projectionMatrix_ = glm::mat4(1.0f);
    glm::mat4 modelMatrix_ = glm::mat4(1.0f);
    float aspectRatio_ = 16.0f / 9.0f;
    float fov_ = 45.0f;
    float near_ = 0.1f;
    float far_ = 1000.0f;
};
