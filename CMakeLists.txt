cmake_minimum_required(VERSION 3.16)
project(IsometricEngine VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)
find_package(glm REQUIRED)

set(SOURCES
    src/main.cpp
    src/core/Window.cpp
    src/core/Input.cpp
    src/core/Timer.cpp
    src/renderer/Shader.cpp
    src/renderer/GLLoader.cpp
    src/renderer/Mesh.cpp
    src/renderer/TerrainMesh.cpp
    src/renderer/Texture.cpp
    src/renderer/Model.cpp
    src/engine/Camera.cpp
    src/engine/Terrain.cpp
    src/engine/Game.cpp
    src/engine/World.cpp
    src/engine/Entity.cpp
    src/engine/GameLoop.cpp
)

set(HEADERS
    src/core/Window.h
    src/core/Input.h
    src/core/Timer.h
    src/renderer/Shader.h
    src/renderer/Mesh.h
    src/renderer/TerrainMesh.h
    src/renderer/Texture.h
    src/renderer/Model.h
    src/engine/Camera.h
    src/engine/Noise.h
    src/engine/Terrain.h
    src/engine/Game.h
    src/engine/World.h
    src/engine/Entity.h
)

add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

target_include_directories(${PROJECT_NAME} PRIVATE src)

target_link_libraries(${PROJECT_NAME}
    OpenGL::OpenGL
    glfw
    glm::glm
    OpenGL::GL
)
