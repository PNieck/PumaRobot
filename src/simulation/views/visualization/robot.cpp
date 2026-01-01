#include "simulation/views/visualization/robot.hpp"

#include "simulation/views/visualization/meshLoader.hpp"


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
    static constexpr float armWidth = 0.4f;
    static constexpr auto joint_scale = glm::vec3(0.3f);
    static constexpr auto arrow_scale = glm::vec3(0.4f);

    // Robot base
    auto model = glm::mat4(1.0f);
    auto scale = glm::vec3(0.6f, 0.2f, 0.6f);
    arm.SetColor(1.f, 1.f, 1.f);
    arm.Render(glm::scale(model, scale), shader);

    // l1
    model *= glm::rotate(model, state.alphas[0], glm::vec3(0.0f, 1.0f, 0.0f));
    scale = glm::vec3(armWidth, params.l1, armWidth);
    arm.SetColor(1.f, 1.f, 0.f);
    arm.Render(glm::scale(model, scale), shader);

    // l2
    model = glm::translate(model, glm::vec3(0.f, params.l1, 0.f));
    model = glm::rotate(model, state.alphas[1], glm::vec3(1.0f, 0.0f, 0.0f));
    auto model_tmp = glm::rotate(model, std::numbers::pi_v<float> / 2.f, glm::vec3(1.0f, 0.0f, 0.0f));
    scale.y = state.q2;
    arm.SetColor(1.f, 0.5f, 0.f);
    joint.Render(glm::scale(model_tmp, joint_scale), shader);
    arm.Render(glm::scale(model_tmp, scale), shader);

    // l3
    model = glm::translate(model, glm::vec3(0.f, 0.f, state.q2));
    model = glm::rotate(model, state.alphas[2], glm::vec3(1.0f, 0.0f, 0.0f));
    scale.y = -params.l3;
    joint.Render(glm::scale(model, joint_scale), shader);
    arm.SetColor(1.f, 1.f, 0.f);
    arm.Render(glm::scale(model, scale), shader);

    // l4
    model = glm::translate(model, glm::vec3(0.f, -params.l3, 0.f));
    model = glm::rotate(model, state.alphas[3], glm::vec3(0.0f, 1.0f, 0.0f));
    model_tmp = glm::rotate(model, std::numbers::pi_v<float> / 2.f, glm::vec3(1.0f, 0.0f, 0.0f));
    scale.y = params.l4;
    joint.Render(glm::scale(model_tmp, joint_scale), shader);
    arm.Render(glm::scale(model_tmp, scale), shader);

    model = glm::translate(model, glm::vec3(0.f, 0.f, params.l4));
    model = glm::rotate(model, state.alphas[4], glm::vec3(0.0f, 0.0f, 1.0f));
    arrow.SetColor(1.f, 0.f, 0.f);
    arrow.Render(glm::scale(model, arrow_scale), shader);

    model_tmp = model * glm::eulerAngleX(glm::half_pi<float>());
    arrow.SetColor(0.f, 1.f, 0.f);
    arrow.Render(glm::scale(model_tmp, arrow_scale), shader);

    model_tmp = model * glm::eulerAngleZ(glm::half_pi<float>());
    arrow.SetColor(0.f, 0.f, 1.f);
    arrow.Render(glm::scale(model_tmp, arrow_scale), shader);
}
