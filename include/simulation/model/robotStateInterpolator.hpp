#pragma once

#include "robotState.hpp"

#include <algorithm>


class RobotStateInterpolator {
public:
    RobotState startState;
    RobotState endState;

    [[nodiscard]]
    RobotState Interpolate(float t) const {
        t = std::clamp(t, 0.0f, 1.0f);

        return {
            startState.q2 + (endState.q2 - startState.q2) * t,
            startState.a1 + (endState.a1 - startState.a1) * t,
            startState.a2 + (endState.a2 - startState.a2) * t,
            startState.a3 + (endState.a3 - startState.a3) * t,
            startState.a4 + (endState.a4 - startState.a4) * t,
            startState.a5 + (endState.a5 - startState.a5) * t,
        };
    }
};
