#include "simulation/views/visualizationManager.hpp"

#include "simulation/controllers/mainController.hpp"


VisualizationManager::VisualizationManager(MainController& controller, const int xRes, const int yRes):
    controller(controller),
    robotInterpolation(RobotInterpolationVisualizationWindowName(), xRes, yRes),
    effectorInterpolation(EffectorInterpolationVisualizationWindowName(), xRes, yRes),
camera({
        .target = glm::vec3(0.f),
        .viewportWidth = xRes,
        .viewportHeight = yRes,
        .fov = std::numbers::pi_v<float> / 4.f,
        .nearPlane = 0.5f,
        .farPlane = 100.0f,
    })
{
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
}


void VisualizationManager::Render()
{
    const auto view = camera.ViewMatrix();
    const auto projection = camera.ProjectionMatrix();
    const auto camParams = camera.GetParameters();

    const auto& robotParams = controller.robotParams;

    phongShader.Use();
    phongShader.SetCameraPosition(camera.GetPosition());
    phongShader.SetLightPosition(glm::vec3(10.0f, 10.f, 10.f));
    phongShader.SetProjectionMatrix(projection);
    phongShader.SetViewMatrix(view);

    robotInterpolation.SetAsDrawTarget();
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    robot.Render(controller.robotInterState, robotParams, phongShader);
    robot.RenderFrame(controller.GetEndFrame(), phongShader);
    robot.RenderFrame(controller.GetStartFrame(), phongShader);
    grid.Render(view, projection, camParams.nearPlane, camParams.farPlane);

    phongShader.Use();

    effectorInterpolation.SetAsDrawTarget();
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    robot.Render(controller.effectorInterState, robotParams, phongShader);
    robot.RenderFrame(controller.GetEndFrame(), phongShader);
    robot.RenderFrame(controller.GetStartFrame(), phongShader);
    grid.Render(view, projection, camParams.nearPlane, camParams.farPlane);

    Visualization::ResetDrawTarget();

    robotInterpolation.Render();
    effectorInterpolation.Render();
}


void VisualizationManager::RotateCamera(const float x, const float y)
{
    const auto oldPos = camera.GetPosition();

    auto rotation = rotate(glm::mat4(1.f), x, glm::vec3(0.f, 1.f, 0.f));

    const auto axis = cross(oldPos, glm::vec3(0.f, 1.f, 0.f));
    rotation = rotate(rotation, y, axis);

    const auto newPos = rotation * glm::vec4(oldPos, 1.f);
    camera.SetPosition(glm::vec3(newPos.x, newPos.y, newPos.z));
}
