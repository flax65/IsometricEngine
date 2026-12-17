# Isometric 3D Engine

Motore di gioco 3D con rendering stile isometrico per desktop (Linux).

## Dipendenze

```bash
sudo apt-get install build-essential cmake libglfw3-dev libglew-dev libglm-dev freeglut3-dev
```

## Build

```bash
mkdir build && cd build
cmake ..
make -j$(nproc)
```

## Esecuzione

```bash
./IsometricEngine
```

## Controlli

| Tasto | Azione |
|-------|--------|
| **W/S** | Ruota camera su asse Y (elevazione) |
| **A/D** | Ruota camera su asse Y (azimuth) |
| **Rotella mouse** | Zoom in/out |
| **Tasto destro + drag** | Ruota camera |
| **ESC** | Chiudi |

## Struttura

```
isometric_engine/
├── CMakeLists.txt
├── shaders/
│   ├── vertex.glsl        # Vertex shader (illuminazione Phong)
│   └── fragment.glsl      # Fragment shader
└── src/
    ├── main.cpp
    ├── core/
    │   ├── Window.cpp/h   # Gestione finestra GLFW
    │   ├── Input.cpp/h    # Input tastiera/mouse
    │   └── Timer.cpp/h    # Timer e FPS
    ├── renderer/
    │   ├── Shader.cpp/h   # Gestione shader OpenGL
    │   ├── Mesh.cpp/h     # Mesh e VBO/VAO
    │   ├── Model.cpp/h    # Model con transform
    │   └── Texture.cpp/h  # Texture (BMP)
    └── engine/
        ├── Camera.cpp/h   # Camera isometrica (sferica)
        ├── Game.cpp/h     # Game loop
        ├── World.cpp/h    # Gestione entità
        └── Entity.cpp/h   # Entità con trasform
```

## Caratteristiche

- Rendering 3D con OpenGL 3.3+
- Camera isometrica con controllo orbitale
- Illuminazione Phong (ambient + diffuse + fresnel rim)
- Supporto mesh con normali per shading
- Struttura modulare e scalabile
