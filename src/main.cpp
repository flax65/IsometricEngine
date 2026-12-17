#include "engine/Game.h"
#include <iostream>

int main() {
    std::cout << "=== Isometric 3D Engine ===" << std::endl;
    
    try {
        Game game(1280, 720, "Isometric 3D Engine");
        game.Run();
    } catch (const std::exception& e) {
        std::cerr << "Errore: " << e.what() << std::endl;
        return -1;
    }
    
    return 0;
}
