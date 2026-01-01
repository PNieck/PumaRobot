#pragma once

#include <array>


struct RobotState {
    float q2 = 1.f;
    std::array<float, 5> alphas {};
};
