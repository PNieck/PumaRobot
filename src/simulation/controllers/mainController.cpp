#include <simulation/controllers/mainController.hpp>

#include <imgui.h>
#include <backends/imgui_impl_glfw.h>
#include <backends/imgui_impl_opengl3.h>

#include <simulation/model/inverseKinematics.hpp>


MainController::MainController(GLFWwindow *window):
    view(*this),
    startFrame(glm::vec3(5.0f), glm::vec3(0.0f)),
    actFrame(glm::vec3(5.0f), glm::vec3(0.0f)),
    endFrame(glm::vec3(5.0f), glm::vec3(0.0f))
{
    const auto glsl_version = "#version 410";
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;

    ImGui::StyleColorsDark();

    ImGui_ImplGlfw_InitForOpenGL(window, true);
#ifdef __EMSCRIPTEN__
    ImGui_ImplGlfw_InstallEmscriptenCanvasResizeCallback("#canvas");
#endif
    ImGui_ImplOpenGL3_Init(glsl_version);

    UpdateRobotPosition();
}


MainController::~MainController()
{
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
}


void MainController::Update()
{
    animationController.Update();

    if (SimulationIsRunning()) {
        const float t = animationController.GetT();

        actFrame.position = positionInterpolator.Interpolate(t);
        actFrame.orientation = quaternionInterpolator.InterpolateSpherically(t);

        auto robotState = RobotInverseKinematics(robotParams, actFrame, prevEffectorInterState);
        if (robotState.has_value()) {
            prevEffectorInterState = effectorInterState;
            effectorInterState = robotState.value();
        }


        robotInterState = robotStateInterpolator.Interpolate(t);
    }
}


void MainController::StartSimulation() {
    const auto startRobotState = RobotInverseKinematics(robotParams, startFrame);
    const auto endRobotState = RobotInverseKinematics(robotParams, endFrame);
    if (!startRobotState.has_value() || !endRobotState.has_value())
        return;

    animationController.StartAnimation();

    positionInterpolator.SetStartPosition(startFrame.position);
    positionInterpolator.SetEndPosition(endFrame.position);

    quaternionInterpolator.SetStartQuaternion(startFrame.orientation);
    quaternionInterpolator.SetEndQuaternion(endFrame.orientation);

    robotStateInterpolator.startState = startRobotState.value();
    robotStateInterpolator.endState = endRobotState.value();

    prevEffectorInterState = startRobotState.value();
}


void MainController::Render()
{
    // Creating a new frame
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    view.Render();

    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}


void MainController::MouseMoved(const int x, const int y)
{
    mouseState.Moved(x, y);

    if (WantToCaptureMouse())
        return;

    if (mouseState.IsButtonClicked(MouseButton::Middle)) {
        const auto offset = mouseState.TranslationGet();
        view.RotateCamera(offset.x * 0.02f, offset.y * 0.02f);
    }
}


void MainController::ScrollMoved(const int offset)
{
    if (WantToCaptureMouse())
        return;

    float val = offset * 0.7f;

    if (val < 0.0f) {
        val = -1.0f / val;
    }

    const auto camPos = view.GetCameraPosition();

    const auto newCamPos = camPos * val;
    view.SetCameraPosition(newCamPos);
}


glm::vec3 MainController::GetStartOrientation() const
{
    return glm::eulerAngles(startFrame.orientation);
}

glm::vec3 MainController::GetEndOrientation() const
{
    return glm::eulerAngles(endFrame.orientation);
}


void MainController::SetStartPosition(const glm::vec3 &position) {
    startFrame.position = position;
    actFrame.position = position;
    UpdateRobotPosition();
}

void MainController::SetStartOrientation(const glm::vec3 &orientation)
{
    startFrame.SetOrientation(orientation);
    actFrame.SetOrientation(orientation);
    UpdateRobotPosition();
}


void MainController::UpdateRobotPosition() {
    auto robotState = RobotInverseKinematics(robotParams, startFrame);
    if (!robotState.has_value())
        inverseKinematicsFound = false;
    else {
        inverseKinematicsFound = true;
        robotInterState = robotState.value();
        effectorInterState = robotInterState;
    }
}


bool MainController::WantToCaptureMouse() const
{
    return !view.MouseOverVisualization();
}
