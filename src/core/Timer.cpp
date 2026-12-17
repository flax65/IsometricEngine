#include "core/Timer.h"

Timer::Timer() {
    lastTime_ = std::chrono::high_resolution_clock::now();
}

void Timer::BeginFrame() {
    auto now = std::chrono::high_resolution_clock::now();
    std::chrono::duration<float> diff = now - lastTime_;
    frameTime_ = diff.count();
    deltaTime_ = frameTime_;
    lastTime_ = now;

    fpsAccumulator_ += deltaTime_;
    frameCount_++;

    if (fpsAccumulator_ >= 1.0f) {
        fps_ = static_cast<float>(frameCount_) / fpsAccumulator_;
        fpsAccumulator_ = 0.0f;
        frameCount_ = 0;
    }
}
