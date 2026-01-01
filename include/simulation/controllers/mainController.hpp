#pragma once

#include <optional>

#include "mouseState.hpp"

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include "../views/view.hpp"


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

    RobotParameters robotParams;
    RobotState robotInterState;
    RobotState effectorInterState;

private:
    MouseState mouseState;

    View view;



    bool simulationStarted = false;

    [[nodiscard]]
    bool WantToCaptureMouse() const;
};
