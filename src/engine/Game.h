#pragma once
#include "core/Window.h"
#include "core/Input.h"
#include "core/Timer.h"
#include "renderer/Shader.h"
#include "renderer/Mesh.h"
#include "engine/Camera.h"
#include "engine/World.h"
#include "engine/Terrain.h"
#include <memory>
#include <vector>

class Game {
public:
    Game(int width, int height, const std::string& title);
    ~Game();

    void Run();

private:
    void Init();
    void GameLoop();
    void Update(float deltaTime);
    void Render();
    void ProcessInput();

    Window* window_;
    Input* input_;
    Timer* timer_;

    std::unique_ptr<Shader> mainShader_;
    std::unique_ptr<Shader> terrainShader_;
    std::unique_ptr<Camera> camera_;

    std::unique_ptr<World> world_;
    std::unique_ptr<Terrain> terrain_;

    void BuildDemoScene();
    void BuildIsometricCube();
    void BuildIsometricFloor();
    void BuildIsometricTree();

    std::unique_ptr<Mesh> floorMesh_;

    // Mesh vertex/index data for sharing
    std::vector<float> cubeVerts_;
    std::vector<GLuint> cubeIdx_;
    std::vector<float> treeVerts_;
    std::vector<GLuint> treeIdx_;
    int vertCount_ = 0;

    void DrawFPS(float x, float y, float fps);
};
