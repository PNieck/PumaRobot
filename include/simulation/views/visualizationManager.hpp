#pragma once

#include "visualization.hpp"
#include "visualization/robot.hpp"
#include "visualization/shaders/phongShader.hpp"
#include "visualization/shaders/stdShader.hpp"
#include "visualization/camera.hpp"
#include "visualization/grid.hpp"


class MainController;


class VisualizationManager {
public:
    VisualizationManager(MainController& controller, int xRes, int yRes);

    void Render();

    void RotateCamera(float x, float y);

    [[nodiscard]]
    glm::vec3 GetCameraPosition() const
        { return camera.GetPosition(); }

    void SetCameraPosition(const glm::vec3& position)
        { camera.SetPosition(position); }

    [[nodiscard]]
    bool IsMouseOver() const
        { return robotInterpolation.IsMouseOverWindow() || effectorInterpolation.IsMouseOverWindow(); }

    static const char* RobotInterpolationVisualizationWindowName()
        { return "Robot interpolation"; }

    static const char* EffectorInterpolationVisualizationWindowName()
        { return "Effector interpolation"; }

private:
    MainController& controller;

    Visualization robotInterpolation;
    Visualization effectorInterpolation;

    StdShader shader;
    PhongShader phongShader;

    Camera camera;
    Grid grid;
    Robot robot;
};
