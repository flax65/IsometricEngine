#pragma once
#include <chrono>

class Timer {
public:
    Timer();

    void BeginFrame();
    float GetDeltaTime() const { return deltaTime_; }
    float GetFrameTime() const { return frameTime_; }
    float GetFPS() const { return fps_; }

private:
    std::chrono::high_resolution_clock::time_point lastTime_;
    float deltaTime_ = 0.0f;
    float frameTime_ = 0.0f;
    float fps_ = 0.0f;
    float fpsAccumulator_ = 0.0f;
    int frameCount_ = 0;
};
