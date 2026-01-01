#include <simulation/views/optionsPanel.hpp>

#include <imgui.h>

#include "simulation/controllers/mainController.hpp"


OptionsPanel::OptionsPanel(MainController &controller):
    controller(controller)
{
}


void OptionsPanel::Render() const {
    ImGui::Begin(WindowName());

    const bool simRuns = controller.SimulationIsRunning();

    ImGui::PushItemWidth(-FLT_MIN);

    RenderRobotParams();
    RenderRobotState();

    ImGui::PopItemWidth();

    ImGui::End();
}


void OptionsPanel::RenderRobotParams() const
{
    ImGui::SeparatorText("Robot parameters");

    ImGui::DragFloat("L1", &controller.robotParams.l1, 0.01f);
    ImGui::DragFloat("L3", &controller.robotParams.l3, 0.01f);
    ImGui::DragFloat("L4", &controller.robotParams.l4, 0.01f);
}


void OptionsPanel::RenderRobotState() const
{
    ImGui::SeparatorText("Robot state");

    ImGui::DragFloat("a1", &controller.robotInterState.alphas[0], 0.01f);
    ImGui::DragFloat("a2", &controller.robotInterState.alphas[1], 0.01f);
    ImGui::DragFloat("q2", &controller.robotInterState.q2, 0.01f);
    ImGui::DragFloat("a3", &controller.robotInterState.alphas[2], 0.01f);
    ImGui::DragFloat("a4", &controller.robotInterState.alphas[3], 0.01f);
    ImGui::DragFloat("a5", &controller.robotInterState.alphas[4], 0.01f);
}
