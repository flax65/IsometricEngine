#pragma once
#include <stdexcept>
#include <GLFW/glfw3.h>
#include <string>

class Window {
public:
    Window(int width, int height, const std::string& title);
    ~Window();

    GLFWwindow* GetGLFWWindow() const { return window_; }
    int GetWidth() const { return width_; }
    int GetHeight() const { return height_; }

    bool ShouldClose() const;
    void PollEvents();
    void SwapBuffers();

private:
    GLFWwindow* window_;
    int width_;
    int height_;
};
