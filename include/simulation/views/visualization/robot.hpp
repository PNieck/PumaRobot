#pragma once

#include "renderObject.hpp"
#include "../../model/robotState.hpp"
#include "../../model/robotParameters.hpp"
#include "../../model/frame.hpp"


class Robot {
public:
    Robot();

    void Render(const RobotState& state, const RobotParameters& params, const PhongShader& shader);

    void RenderFrame(const Frame& frame, const PhongShader &shader);
    void RenderFrame(const glm::mat4& modelMtx, const PhongShader &shader);

private:
    RenderObject arm;
    RenderObject joint;
    RenderObject arrow;

    static constexpr float armWidth = 0.4f;
    static constexpr auto jointScale = glm::vec3(0.3f);
    static constexpr auto arrowScale = glm::vec3(0.4f);
};
