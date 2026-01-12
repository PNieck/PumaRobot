#pragma once

#include <algorithm>
#include <chrono>

class AnimationController {
public:
    explicit AnimationController(const float intervalSeconds=1.f):
        interval(std::chrono::duration<float>(intervalSeconds)) {}

    void Update() {
        if (animationStarted)
            actualTime = std::chrono::high_resolution_clock::now();
    }

    void StartAnimation() {
        startTime = std::chrono::high_resolution_clock::now();

        animationStarted = true;
    }

    void EndAnimation() {
        animationStarted = false;
    }

    [[nodiscard]]
    bool AnimationStarted() const
        { return animationStarted; }

    [[nodiscard]]
    float GetT() {
        float t = (actualTime - startTime) / interval;
        t = std::clamp(t, 0.f, 1.f);
        if (t == 1.f)
            EndAnimation();

        return t;
    }

private:
    std::chrono::duration<float> interval;
    std::chrono::time_point<std::chrono::system_clock> startTime;
    std::chrono::time_point<std::chrono::system_clock> actualTime;

    bool animationStarted = false;
};