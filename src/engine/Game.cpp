#include "engine/Game.h"
#include "renderer/GLLoader.h"
#include <iostream>

static std::string LoadShaderSource(const std::string& path) {
    FILE* f = fopen(path.c_str(), "r");
    if (!f) return "";
    fseek(f, 0, SEEK_END);
    long len = ftell(f);
    fseek(f, 0, SEEK_SET);
    std::string content(len, '\0');
    fread(&content[0], 1, len, f);
    fclose(f);
    return content;
}

Game::Game(int width, int height, const std::string& title)
    : window_(nullptr), input_(nullptr), timer_(nullptr) {
    Init();
    BuildDemoScene();
}

Game::~Game() {
    delete window_;
    delete input_;
    delete timer_;
}

void Game::Init() {
    window_ = new Window(1280, 720, "Isometric 3D Engine");

    Input::onResize = [](Window* w) {
        if (w) {
            glViewport(0, 0, w->GetWidth(), w->GetHeight());
        }
    };

    input_ = new Input(window_->GetGLFWWindow());
    input_->SetWindow(window_);
    timer_ = new Timer();
    camera_ = std::make_unique<Camera>(window_->GetWidth(), window_->GetHeight());
    camera_->SetDistance(20.0f);  // Start further away

    std::string vertexSrc = LoadShaderSource("shaders/vertex.glsl");
    std::string fragmentSrc = LoadShaderSource("shaders/fragment.glsl");
    mainShader_ = std::make_unique<Shader>(vertexSrc, fragmentSrc);

    std::string terrainVertexSrc = LoadShaderSource("shaders/terrain_vertex.glsl");
    std::string terrainFragmentSrc = LoadShaderSource("shaders/terrain_fragment.glsl");
    terrainShader_ = std::make_unique<Shader>(terrainVertexSrc, terrainFragmentSrc);

    terrain_ = std::make_unique<Terrain>(40.0f, 128, 4.5f, 1337);

    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);
    glDisable(GL_CULL_FACE);
    glClearColor(0.15f, 0.2f, 0.3f, 1.0f);

    std::cout << "OpenGL initialized successfully!" << std::endl;
}

void Game::BuildDemoScene() {
    world_ = std::make_unique<World>();

    BuildIsometricCube();
    BuildIsometricFloor();
    BuildIsometricTree();

    // No flat floor - the terrain replaces it

    // Place cubes on the terrain surface
    for (int x = -2; x <= 2; x++) {
        for (int z = -2; z <= 2; z++) {
            if ((x + z) % 3 == 0) continue;
            float px = x * 1.5f;
            float pz = z * 1.5f;
            float py = terrain_->GetHeightAt(px, pz);
            auto* cube = world_->AddCube(px, py, pz, 1.4f, 1.4f, 1.4f, cubeVerts_, cubeIdx_);
            cube->SetColor(0.4f + abs(x) * 0.1f, 0.5f + abs(z) * 0.1f, 0.6f);
        }
    }

    // Place trees on the terrain surface
    float treePositions[][2] = {
        {-3.5f, -3.5f}, {4.0f, 2.0f}, {-2.0f, 4.0f},
        {6.0f, -5.0f}, {-6.0f, 5.0f}, {3.0f, 7.0f},
        {-7.0f, -2.0f}, {7.0f, -3.0f}, {-4.0f, 8.0f},
    };
    for (auto& tp : treePositions) {
        float py = terrain_->GetHeightAt(tp[0], tp[1]);
        world_->AddTree(tp[0], py, tp[1], treeVerts_, treeIdx_);
    }

    // A tower on the highest nearby point
    float tpy = terrain_->GetHeightAt(0.0f, -3.0f);
    auto* tower = world_->AddCube(0, tpy, -3, 1.5f, 4.5f, 1.5f, cubeVerts_, cubeIdx_);
    tower->SetColor(0.5f, 0.4f, 0.35f);
}

void Game::BuildIsometricCube() {
    std::vector<float> vertices = {
        // Front face (z+)
        -0.5f, -0.5f,  0.5f,  0.0f, 0.0f, 1.0f, 0.8f,
         0.5f, -0.5f,  0.5f,  0.0f, 0.0f, 1.0f, 0.8f,
         0.5f,  0.5f,  0.5f,  0.0f, 0.0f, 1.0f, 0.8f,
        -0.5f, -0.5f,  0.5f,  0.0f, 0.0f, 1.0f, 0.8f,
         0.5f,  0.5f,  0.5f,  0.0f, 0.0f, 1.0f, 0.8f,
        -0.5f,  0.5f,  0.5f,  0.0f, 0.0f, 1.0f, 0.8f,

        // Back face (z-)
        -0.5f, -0.5f, -0.5f,  0.0f, 0.0f,-1.0f, 0.4f,
         0.5f, -0.5f, -0.5f,  0.0f, 0.0f,-1.0f, 0.4f,
         0.5f,  0.5f, -0.5f,  0.0f, 0.0f,-1.0f, 0.4f,
        -0.5f, -0.5f, -0.5f,  0.0f, 0.0f,-1.0f, 0.4f,
         0.5f,  0.5f, -0.5f,  0.0f, 0.0f,-1.0f, 0.4f,
        -0.5f,  0.5f, -0.5f,  0.0f, 0.0f,-1.0f, 0.4f,

        // Right face (x+)
        0.5f, -0.5f,  0.5f,  1.0f, 0.0f, 0.0f, 0.6f,
        0.5f,  0.5f,  0.5f,  1.0f, 0.0f, 0.0f, 0.6f,
         0.5f,  0.5f, -0.5f,  1.0f, 0.0f, 0.0f, 0.6f,
        0.5f, -0.5f,  0.5f,  1.0f, 0.0f, 0.0f, 0.6f,
         0.5f,  0.5f, -0.5f,  1.0f, 0.0f, 0.0f, 0.6f,
         0.5f, -0.5f, -0.5f,  1.0f, 0.0f, 0.0f, 0.6f,

        // Left face (x-)
        -0.5f, -0.5f,  0.5f, -1.0f, 0.0f, 0.0f, 0.7f,
        -0.5f, -0.5f, -0.5f, -1.0f, 0.0f, 0.0f, 0.7f,
        -0.5f,  0.5f, -0.5f, -1.0f, 0.0f, 0.0f, 0.7f,
        -0.5f, -0.5f,  0.5f, -1.0f, 0.0f, 0.0f, 0.7f,
        -0.5f,  0.5f, -0.5f, -1.0f, 0.0f, 0.0f, 0.7f,
        -0.5f,  0.5f,  0.5f, -1.0f, 0.0f, 0.0f, 0.7f,

        // Top face (y+)
        -0.5f,  0.5f,  0.5f,  0.0f, 1.0f, 0.0f, 0.9f,
         0.5f,  0.5f,  0.5f,  0.0f, 1.0f, 0.0f, 0.9f,
         0.5f,  0.5f, -0.5f,  0.0f, 1.0f, 0.0f, 0.9f,
        -0.5f,  0.5f,  0.5f,  0.0f, 1.0f, 0.0f, 0.9f,
         0.5f,  0.5f, -0.5f,  0.0f, 1.0f, 0.0f, 0.9f,
        -0.5f,  0.5f, -0.5f,  0.0f, 1.0f, 0.0f, 0.9f,

        // Bottom face (y-)
        -0.5f, -0.5f,  0.5f,  0.0f,-1.0f, 0.0f, 0.3f,
         0.5f, -0.5f, -0.5f,  0.0f,-1.0f, 0.0f, 0.3f,
         0.5f, -0.5f,  0.5f,  0.0f,-1.0f, 0.0f, 0.3f,
        -0.5f, -0.5f,  0.5f,  0.0f,-1.0f, 0.0f, 0.3f,
        -0.5f, -0.5f, -0.5f,  0.0f,-1.0f, 0.0f, 0.3f,
         0.5f, -0.5f, -0.5f,  0.0f,-1.0f, 0.0f, 0.3f,
    };

    std::vector<GLuint> indices = {
        // Each face has 6 vertices (2 triangles)
        // Front face: verts 0-5
        0, 1, 2,  3, 4, 5,
        // Back face: verts 6-11
        6, 7, 8,  9, 10, 11,
        // Right face: verts 12-17
        12, 13, 14,  15, 16, 17,
        // Left face: verts 18-23
        18, 19, 20,  21, 22, 23,
        // Top face: verts 24-29
        24, 25, 26,  27, 28, 29,
        // Bottom face: verts 30-35
        30, 31, 32,  33, 34, 35,
    };

    cubeVerts_ = std::move(vertices);
    cubeIdx_ = std::move(indices);
}

void Game::BuildIsometricFloor() {
    std::vector<float> vertices = {
        -10.0f, 0.0f, -10.0f,  0.0f, 1.0f, 0.0f, 0.5f,
        10.0f, 0.0f, -10.0f,  0.0f, 1.0f, 0.0f, 0.5f,
        10.0f, 0.0f,  10.0f,  0.0f, 1.0f, 0.0f, 0.5f,
        -10.0f, 0.0f, -10.0f,  0.0f, 1.0f, 0.0f, 0.5f,
        10.0f, 0.0f,  10.0f,  0.0f, 1.0f, 0.0f, 0.5f,
        -10.0f, 0.0f,  10.0f,  0.0f, 1.0f, 0.0f, 0.5f,
    };

    std::vector<GLuint> indices = { 0, 1, 2, 3, 4, 5 };

    floorMesh_ = std::make_unique<Mesh>(vertices, indices);
}

void Game::BuildIsometricTree() {
    std::vector<float> vertices;
    std::vector<GLuint> indices;

    auto addVert = [&](float x, float y, float z, float nx, float ny, float nz, float diff) {
        vertices.push_back(x); vertices.push_back(y); vertices.push_back(z);
        vertices.push_back(nx); vertices.push_back(ny); vertices.push_back(nz);
        vertices.push_back(diff);
        return vertCount_++;
    };

    auto addTri = [&](int a, int b, int c) {
        indices.push_back(a); indices.push_back(b); indices.push_back(c);
    };

    vertCount_ = 0;
    int sides = 8;
    float trunkHeight = 1.0f;
    float trunkRadius = 0.15f;

    // Build trunk as cylinder with two rings of vertices per side
    for (int i = 0; i < sides; i++) {
        float a1 = 2.0f * 3.14159f * i / sides;
        float a2 = 2.0f * 3.14159f * (i + 1) / sides;
        float nx = cos((a1 + a2) * 0.5f);
        float nz = sin((a1 + a2) * 0.5f);

        int b1 = addVert(trunkRadius * cos(a1), 0, trunkRadius * sin(a1), nx, 0, nz, 0.45f);
        int b2 = addVert(trunkRadius * cos(a2), 0, trunkRadius * sin(a2), nx, 0, nz, 0.45f);
        int t1 = addVert(trunkRadius * cos(a1), trunkHeight, trunkRadius * sin(a1), nx, 0, nz, 0.45f);
        int t2 = addVert(trunkRadius * cos(a2), trunkHeight, trunkRadius * sin(a2), nx, 0, nz, 0.45f);

        addTri(b1, b2, t2);
        addTri(b1, t2, t1);
    }

    // Build foliage as cone: base ring + apex
    float foliageBase = trunkHeight;
    float foliageTop = 2.6f;
    float foliageRadius = 0.85f;
    int apex = addVert(0, foliageTop, 0, 0, 1, 0, 0.75f);

    for (int i = 0; i < sides; i++) {
        float a1 = 2.0f * 3.14159f * i / sides;
        float a2 = 2.0f * 3.14159f * (i + 1) / sides;
        float nx = cos((a1 + a2) * 0.5f);
        float nz = sin((a1 + a2) * 0.5f);
        float ny = 0.5f;

        int v1 = addVert(foliageRadius * cos(a1), foliageBase, foliageRadius * sin(a1), nx, ny, nz, 0.55f);
        int v2 = addVert(foliageRadius * cos(a2), foliageBase, foliageRadius * sin(a2), nx, ny, nz, 0.55f);

        addTri(v1, v2, apex);
    }

    treeVerts_ = std::move(vertices);
    treeIdx_ = std::move(indices);
}
