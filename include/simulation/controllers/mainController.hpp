#pragma once

#include "mouseState.hpp"
#include "animationController.hpp"

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include "../views/view.hpp"

#include "../model/frame.hpp"
#include "../model/positionInterpolator.hpp"
#include "../model/quaternionInterpolator.hpp"
#include "../model/robotStateInterpolator.hpp"


class MainController {
public:
    explicit MainController(GLFWwindow* window);
    ~MainController();

    void Update();

    void StartSimulation();

    void StopSimulation()
        { animationController.EndAnimation(); }

    [[nodiscard]]
    bool SimulationIsRunning() const
        { return animationController.AnimationStarted(); }

    void Render();

    void MouseClicked(const MouseButton button)
        { mouseState.ButtonClicked(button); }

    void MouseReleased(const MouseButton button)
        { mouseState.ButtonReleased(button); }

    void MouseMoved(int x, int y);
    void ScrollMoved(int offset);

    [[nodiscard]]
    const glm::vec3& GetStartPosition() const
        { return startFrame.position; }

    [[nodiscard]]
    glm::vec3 GetStartOrientation() const;

    [[nodiscard]]
    const glm::vec3& GetEndPosition() const
        { return endFrame.position; }

    [[nodiscard]]
    glm::vec3 GetEndOrientation() const;

    [[nodiscard]]
    const Frame& GetStartFrame() const
        { return startFrame; }

    [[nodiscard]]
    const Frame& GetEndFrame() const
        { return endFrame; }

    void SetStartPosition(const glm::vec3& position);
    void SetStartOrientation(const glm::vec3& orientation);

    void SetEndPosition(const glm::vec3& position)
        { endFrame.position = position; }
    void SetEndOrientation(const glm::vec3& orientation)
        { endFrame.SetOrientation(orientation); }

    [[nodiscard]]
    bool InvertedKinematicsFound() const
        { return inverseKinematicsFound; }

    RobotParameters robotParams;
    RobotState robotInterState;
    RobotState effectorInterState;
    RobotState prevEffectorInterState;

private:
    MouseState mouseState;

    View view;

    AnimationController animationController;
    PositionInterpolator positionInterpolator;
    QuaternionInterpolator quaternionInterpolator;
    RobotStateInterpolator robotStateInterpolator;

    Frame startFrame;
    Frame actFrame;
    Frame endFrame;

    bool inverseKinematicsFound = false;

    void UpdateRobotPosition();

    [[nodiscard]]
    bool WantToCaptureMouse() const;
};
