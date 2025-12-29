#include <simulation/controllers/mainController.hpp>

#include <imgui.h>
#include <backends/imgui_impl_glfw.h>
#include <backends/imgui_impl_opengl3.h>


MainController::MainController(GLFWwindow *window):
    optionsPanel(*this),
    visualizationRobotInterpolation(RobotInterpolationVisualizationWindowName(), 1280, 720),
    visualizationEffectorInterpolation(EffectorInterpolationVisualizationWindowName(), 1280, 720)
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
}


MainController::~MainController()
{
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
}


void MainController::Update()
{

}


void MainController::StartSimulation() {
    simulationStarted = true;
}


void MainController::Render()
{
    // Creating a new frame
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    dockingSpace.Render();
    optionsPanel.Render();

    visualizationEffectorInterpolation.Render();
    visualizationRobotInterpolation.Render();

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
        visualizationRobotInterpolation.RotateCamera(
            offset.x * 0.02f, offset.y * 0.02f
        );

        const auto camPos = visualizationRobotInterpolation.GetCameraPosition();
        visualizationEffectorInterpolation.SetCameraPosition(camPos);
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

    const auto camPos = visualizationRobotInterpolation.GetCameraPosition();

    const auto newCamPos = camPos * val;
    visualizationRobotInterpolation.SetCameraPosition(newCamPos);
    visualizationEffectorInterpolation.SetCameraPosition(newCamPos);
}


bool MainController::WantToCaptureMouse() const
{
    return !(visualizationEffectorInterpolation.IsMouseOverWindow() || visualizationRobotInterpolation.IsMouseOverWindow());
}
