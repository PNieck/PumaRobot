#pragma once

#include "renderObject.hpp"
#include "../../model/robotState.hpp"
#include "../../model/robotParameters.hpp"


class Robot {
public:
    Robot();

    void Render(const RobotState& state, const RobotParameters& params, const PhongShader& shader);

private:
    RenderObject arm;
    RenderObject joint;
    RenderObject arrow;
};
