#include "engine/Game.h"
#include <iostream>

void Game::Run() {
    while (!window_->ShouldClose()) {
        glfwPollEvents();
        timer_->BeginFrame();
        ProcessInput();
        Update(timer_->GetDeltaTime());
        Render();
        window_->SwapBuffers();
    }
}

void Game::Update(float deltaTime) {
    // WASD camera rotation
    float rotSpeed = 1.5f * deltaTime;
    if (input_->IsKeyPressed(Key::A)) {
        camera_->SetAzimuth(camera_->GetAzimuth() + rotSpeed);
    }
    if (input_->IsKeyPressed(Key::D)) {
        camera_->SetAzimuth(camera_->GetAzimuth() - rotSpeed);
    }
    if (input_->IsKeyPressed(Key::W)) {
        camera_->SetElevation(camera_->GetElevation() + rotSpeed);
    }
    if (input_->IsKeyPressed(Key::S)) {
        camera_->SetElevation(camera_->GetElevation() - rotSpeed);
    }

    // Mouse drag rotation (right button)
    if (input_->IsMouseButtonPressed(MouseButton::RIGHT)) {
        float newAz = camera_->GetAzimuth() + input_->GetMouseDX() * 0.3f;
        camera_->SetAzimuth(newAz);
        float newEl = camera_->GetElevation() + input_->GetMouseDY() * 0.3f;
        camera_->SetElevation(newEl);
    }

    // Scroll zoom
    float scroll = input_->GetScrollDelta();
    if (scroll != 0) {
        camera_->SetDistance(camera_->GetDistance() - scroll * 0.3f);
    }

    input_->Update();
    world_->Update(deltaTime);
}

void Game::Render() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    camera_->SetAspectRatio(static_cast<float>(window_->GetWidth()) / window_->GetHeight());

    // Render terrain with its own shader
    terrainShader_->Use();
    terrainShader_->SetMat4("uModel", glm::value_ptr(glm::mat4(1.0f)));
    terrainShader_->SetMat4("uView", glm::value_ptr(camera_->GetViewMatrix()));
    terrainShader_->SetMat4("uProjection", glm::value_ptr(camera_->GetProjectionMatrix()));
    terrainShader_->SetVec3("uLightDir", 0.5f, 1.0f, 0.3f);
    terrainShader_->SetVec3("uViewPos",
        camera_->GetPosition().x, camera_->GetPosition().y, camera_->GetPosition().z);

    terrain_->GetMesh().Bind();
    terrain_->GetMesh().Draw();
    terrain_->GetMesh().Unbind();

    // Render objects with the main shader
    mainShader_->Use();
    mainShader_->SetMat4("uView", glm::value_ptr(camera_->GetViewMatrix()));
    mainShader_->SetMat4("uProjection", glm::value_ptr(camera_->GetProjectionMatrix()));
    mainShader_->SetVec3("uLightDir", 0.5f, 1.0f, 0.3f);

    world_->Render(mainShader_.get(), camera_->GetModelMatrix());
}

void Game::ProcessInput() {
    // Window close handled by GLFW
}
