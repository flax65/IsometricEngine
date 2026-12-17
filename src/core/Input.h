#pragma once
#include <functional>
#include <unordered_map>
#include <GL/gl.h>
#include <GLFW/glfw3.h>

class Window;

enum class Key {
    SPACE = GLFW_KEY_SPACE,
    A = GLFW_KEY_A, B = GLFW_KEY_B, C = GLFW_KEY_C,
    D = GLFW_KEY_D, E = GLFW_KEY_E, F = GLFW_KEY_F,
    G = GLFW_KEY_G, H = GLFW_KEY_H, I = GLFW_KEY_I,
    J = GLFW_KEY_J, K = GLFW_KEY_K, L = GLFW_KEY_L,
    M = GLFW_KEY_M, N = GLFW_KEY_N, O = GLFW_KEY_O,
    P = GLFW_KEY_P, Q = GLFW_KEY_Q, R = GLFW_KEY_R,
    S = GLFW_KEY_S, T = GLFW_KEY_T, U = GLFW_KEY_U,
    V = GLFW_KEY_V, W = GLFW_KEY_W, X = GLFW_KEY_X,
    Y = GLFW_KEY_Y, Z = GLFW_KEY_Z,
    ESCAPE = GLFW_KEY_ESCAPE, ENTER = GLFW_KEY_ENTER,
    UP = GLFW_KEY_UP, DOWN = GLFW_KEY_DOWN,
    LEFT = GLFW_KEY_LEFT, RIGHT = GLFW_KEY_RIGHT,
    LEFT_SHIFT = GLFW_KEY_LEFT_SHIFT, RIGHT_SHIFT = GLFW_KEY_RIGHT_SHIFT,
};

enum class MouseButton {
    LEFT = GLFW_MOUSE_BUTTON_LEFT,
    RIGHT = GLFW_MOUSE_BUTTON_RIGHT,
    MIDDLE = GLFW_MOUSE_BUTTON_MIDDLE,
};

class Input {
public:
    Input(GLFWwindow* window);

    bool IsKeyPressed(Key key) const;
    bool IsKeyJustPressed(Key key);
    bool IsMouseButtonPressed(MouseButton button) const;

    float GetMouseX() const { return mouseX_; }
    float GetMouseY() const { return mouseY_; }
    void GetMousePos(float& x, float& y) const { x = mouseX_; y = mouseY_; }
    float GetMouseDX() const { return mouseDX_; }
    float GetMouseDY() const { return mouseDY_; }
    float GetScrollDelta() const { return scrollDelta_; }

    bool IsCameraRotating() const { return cameraRotating_; }
    float GetCameraRotationSpeed() const { return cameraRotationSpeed_; }

    void Update();

    static std::function<void(Window*)> onResize;
    void SetWindow(Window* w) { windowObj_ = w; }

private:
    GLFWwindow* window_;
    Window* windowObj_ = nullptr;
    std::unordered_map<int, bool> keys_;
    std::unordered_map<int, bool> keysJustPressed_;
    std::unordered_map<int, bool> mouseButtons_;

    float mouseX_ = 0, mouseY_ = 0;
    float prevMouseX_ = 0, prevMouseY_ = 0;
    float mouseDX_ = 0, mouseDY_ = 0;
    float scrollDelta_ = 0;
    bool hasMouseMoved_ = false;

    bool cameraRotating_ = false;
    float cameraRotationSpeed_ = 0.0f;

    static void KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);
    static void MouseCallback(GLFWwindow* window, double xpos, double ypos);
    static void ScrollCallback(GLFWwindow* window, double xoffset, double yoffset);
    static void ResizeCallback(GLFWwindow* window, int width, int height);
    static void MouseButtonCallback(GLFWwindow* window, int button, int action, int mods);
};
