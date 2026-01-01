#pragma once

#include <array>


struct RobotState {
    float q2 = 0.2f;
    std::array<float, 5> alphas {};
};
