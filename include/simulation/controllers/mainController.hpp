#pragma once

#include <optional>

#include "mouseState.hpp"

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include "../views/dockingSpace.hpp"
#include "../views/optionsPanel.hpp"
#include "../views/visualization.hpp"


class MainController {
public:
    explicit MainController(GLFWwindow* window);
    ~MainController();

    void Update();

    void StartSimulation();

    void StopSimulation()
        { simulationStarted = false; }

    [[nodiscard]]
    bool SimulationIsRunning() const
        { return simulationStarted; }

    void Render();

    void MouseClicked(const MouseButton button)
        { mouseState.ButtonClicked(button); }

    void MouseReleased(const MouseButton button)
        { mouseState.ButtonReleased(button); }

    void MouseMoved(int x, int y);
    void ScrollMoved(int offset);

    static const char* RobotInterpolationVisualizationWindowName()
        { return "Robot interpolation"; }

    static const char* EffectorInterpolationVisualizationWindowName()
        { return "Effector interpolation"; }

private:
    MouseState mouseState;

    DockingSpace dockingSpace;
    OptionsPanel optionsPanel;
    Visualization visualizationRobotInterpolation;
    Visualization visualizationEffectorInterpolation;

    bool simulationStarted = false;

    [[nodiscard]]
    bool WantToCaptureMouse() const;
};
