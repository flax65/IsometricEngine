#include "core/Input.h"
#include "core/Window.h"
#include <algorithm>

std::function<void(Window*)> Input::onResize;

Input::Input(GLFWwindow* window) : window_(window) {
    // Set window user pointer to this Input instance (callbacks cast to Input*)
    glfwSetWindowUserPointer(window_, this);
    glfwSetKeyCallback(window_, KeyCallback);
    glfwSetCursorPosCallback(window_, MouseCallback);
    glfwSetScrollCallback(window_, ScrollCallback);
    glfwSetWindowSizeCallback(window_, ResizeCallback);
    glfwSetMouseButtonCallback(window_, MouseButtonCallback);
}

bool Input::IsKeyPressed(Key key) const {
    auto it = keys_.find(static_cast<int>(key));
    return it != keys_.end() && it->second;
}

bool Input::IsKeyJustPressed(Key key) {
    auto it = keysJustPressed_.find(static_cast<int>(key));
    if (it != keysJustPressed_.end()) {
        bool pressed = it->second;
        it->second = false;
        return pressed;
    }
    return false;
}

bool Input::IsMouseButtonPressed(MouseButton button) const {
    auto it = mouseButtons_.find(static_cast<int>(button));
    return it != mouseButtons_.end() && it->second;
}

void Input::Update() {
    // Compute mouse delta from last frame
    mouseDX_ = mouseX_ - prevMouseX_;
    mouseDY_ = mouseY_ - prevMouseY_;
    prevMouseX_ = mouseX_;
    prevMouseY_ = mouseY_;

    cameraRotating_ = IsMouseButtonPressed(MouseButton::RIGHT);
    cameraRotationSpeed_ = std::min(std::abs(mouseDX_) * 0.01f, 0.1f);
    scrollDelta_ = 0; // reset after consumption
}

void Input::KeyCallback(GLFWwindow* window, int key, int, int action, int) {
    auto* input = static_cast<Input*>(glfwGetWindowUserPointer(window));
    if (!input) return;

    bool down = action == GLFW_PRESS || action == GLFW_REPEAT;
    input->keys_[key] = down;

    if (action == GLFW_PRESS) {
        input->keysJustPressed_[key] = true;
    }
}

void Input::MouseCallback(GLFWwindow* window, double xpos, double ypos) {
    auto* input = static_cast<Input*>(glfwGetWindowUserPointer(window));
    if (!input) return;

    input->mouseX_ = static_cast<float>(xpos);
    input->mouseY_ = static_cast<float>(ypos);
    input->hasMouseMoved_ = true;
}

void Input::ScrollCallback(GLFWwindow* window, double xoffset, double yoffset) {
    (void)xoffset;
    auto* input = static_cast<Input*>(glfwGetWindowUserPointer(window));
    if (!input) return;

    input->scrollDelta_ += static_cast<float>(yoffset);
}

void Input::ResizeCallback(GLFWwindow* window, int width, int height) {
    (void)width;
    (void)height;
    auto* input = static_cast<Input*>(glfwGetWindowUserPointer(window));
    if (onResize && input) {
        onResize(input->windowObj_);
    }
}

void Input::MouseButtonCallback(GLFWwindow* window, int button, int action, int mods) {
    (void)mods;
    auto* input = static_cast<Input*>(glfwGetWindowUserPointer(window));
    if (!input) return;

    bool down = (action == GLFW_PRESS);
    input->mouseButtons_[button] = down;
}
