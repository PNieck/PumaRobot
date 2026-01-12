#include "simulation/views/visualization/robot.hpp"

#include "simulation/views/visualization/meshLoader.hpp"

#include <glm/gtx/quaternion.hpp>


Robot::Robot()
{
    auto [vertices, indices] = MeshLoader::LoadWithNormals("../../models/arrow.obj");
    arrow.UpdateMesh(vertices, indices);

    std::tie(vertices, indices) = MeshLoader::LoadWithNormals("../../models/joint.obj");
    joint.UpdateMesh(vertices, indices);

    std::tie(vertices, indices) = MeshLoader::LoadWithNormals("../../models/arm.obj");
    arm.UpdateMesh(vertices, indices);
}


void Robot::Render(const RobotState &state, const RobotParameters& params, const PhongShader &shader)
{
    // Robot base
    auto model = glm::mat4(1.0f);
    auto scale = glm::vec3(0.6f, 0.2f, 0.6f);
    arm.SetColor(1.f, 1.f, 1.f);
    arm.Render(glm::scale(model, scale), shader);

    // l1
    model *= glm::rotate(model, state.a1, glm::vec3(0.0f, 1.0f, 0.0f));
    scale = glm::vec3(armWidth, params.l1, armWidth);
    arm.SetColor(1.f, 1.f, 0.f);
    arm.Render(glm::scale(model, scale), shader);

    // l2
    model = glm::translate(model, glm::vec3(0.f, params.l1, 0.f));
    model = glm::rotate(model, state.a2, glm::vec3(1.0f, 0.0f, 0.0f));
    auto model_tmp = glm::rotate(model, std::numbers::pi_v<float> / 2.f, glm::vec3(1.0f, 0.0f, 0.0f));
    scale.y = state.q2;
    arm.SetColor(1.f, 0.5f, 0.f);
    joint.Render(glm::scale(model_tmp, jointScale), shader);
    arm.Render(glm::scale(model_tmp, scale), shader);

    // l3
    model = glm::translate(model, glm::vec3(0.f, 0.f, state.q2));
    model = glm::rotate(model, state.a3, glm::vec3(1.0f, 0.0f, 0.0f));
    scale.y = -params.l3;
    joint.Render(glm::scale(model, jointScale), shader);
    arm.SetColor(1.f, 1.f, 0.f);
    arm.Render(glm::scale(model, scale), shader);

    // l4
    model = glm::translate(model, glm::vec3(0.f, -params.l3, 0.f));
    model = glm::rotate(model, state.a4, glm::vec3(0.0f, 1.0f, 0.0f));
    model_tmp = glm::rotate(model, std::numbers::pi_v<float> / 2.f, glm::vec3(1.0f, 0.0f, 0.0f));
    scale.y = params.l4;
    joint.Render(glm::scale(model_tmp, jointScale), shader);
    arm.Render(glm::scale(model_tmp, scale), shader);

    // Frame
    model = glm::translate(model, glm::vec3(0.f, 0.f, params.l4));
    model = glm::rotate(model, state.a5, glm::vec3(0.0f, 0.0f, 1.0f));

    RenderFrame(model, shader);
}


void Robot::RenderFrame(const Frame &frame, const PhongShader &shader)
{
    auto model = glm::mat4(1.0f);
    model = glm::translate(model, frame.position);
    model = model * glm::toMat4(frame.orientation);

    RenderFrame(model, shader);
}


void Robot::RenderFrame(const glm::mat4 &modelMtx, const PhongShader &shader)
{
    arrow.SetColor(1.f, 0.f, 0.f);
    arrow.Render(glm::scale(modelMtx, arrowScale), shader);

    auto model_tmp = modelMtx * glm::eulerAngleX(glm::half_pi<float>());
    arrow.SetColor(0.f, 1.f, 0.f);
    arrow.Render(glm::scale(model_tmp, arrowScale), shader);

    model_tmp = modelMtx * glm::eulerAngleZ(-glm::half_pi<float>());
    arrow.SetColor(0.f, 0.f, 1.f);
    arrow.Render(glm::scale(model_tmp, arrowScale), shader);
}
