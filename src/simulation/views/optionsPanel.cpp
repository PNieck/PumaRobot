#include <simulation/views/optionsPanel.hpp>

#include <imgui.h>

#include "simulation/controllers/mainController.hpp"
#include "simulation/views/optionsPanel/angle.hpp"


OptionsPanel::OptionsPanel(MainController &controller):
    controller(controller)
{
}


void OptionsPanel::Render() const {
    ImGui::Begin(WindowName());

    const bool simRuns = controller.SimulationIsRunning();

    ImGui::PushItemWidth(-FLT_MIN);

    RenderStartStopButton(simRuns);
    RenderRobotParams();
    RenderRobotState();
    RenderStartFrame();
    RenderEndFrame();

    ImGui::PopItemWidth();

    ImGui::End();
}


void OptionsPanel::RenderStartStopButton(const bool simRuns) const
{
    ImGui::SeparatorText("Simulation");

    ImGui::BeginDisabled(simRuns);
    if (ImGui::Button("Start")) {
        controller.StartSimulation();
    }
    ImGui::EndDisabled();

    ImGui::SameLine();

    ImGui::BeginDisabled(!simRuns);
    if (ImGui::Button("Stop")) {
        controller.StopSimulation();
    }
    ImGui::EndDisabled();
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

    ImGui::DragFloat("a1", &controller.effectorInterState.a1, 0.01f);
    ImGui::DragFloat("a2", &controller.effectorInterState.a2, 0.01f);
    ImGui::DragFloat("q2", &controller.effectorInterState.q2, 0.01f);
    ImGui::DragFloat("a3", &controller.effectorInterState.a3, 0.01f);
    ImGui::DragFloat("a4", &controller.effectorInterState.a4, 0.01f);
    ImGui::DragFloat("a5", &controller.effectorInterState.a5, 0.01f);
}

void OptionsPanel::RenderStartFrame() const
{
    ImGui::SeparatorText("Start frame");

    static auto eulerAngles = glm::vec3(0.f, 0.f, 0.f);

    const glm::vec3& startPos = controller.GetStartPosition();
    float coordinates[4] = { startPos.x, startPos.y, startPos.z };

    ImGui::Text("Position");
    if (ImGui::DragFloat3("##StartPosition", coordinates, 0.01f))
        controller.SetStartPosition(glm::vec3(coordinates[0], coordinates[1], coordinates[2]));

    coordinates[0] = Angle::FromRadians(eulerAngles.x).ToDegrees();
    coordinates[1] = Angle::FromRadians(eulerAngles.y).ToDegrees();
    coordinates[2] = Angle::FromRadians(eulerAngles.z).ToDegrees();

    ImGui::Text("Euler angles (XYZ)");
    if (ImGui::DragFloat3("##StartEulerAngles", coordinates, 0.1f)) {
        eulerAngles = glm::vec3(
            Angle::FromDegrees(coordinates[0]).ToRadians(),
            Angle::FromDegrees(coordinates[1]).ToRadians(),
            Angle::FromDegrees(coordinates[2]).ToRadians()
        );

        controller.SetStartOrientation(eulerAngles);
    }

    const bool found = controller.InvertedKinematicsFound();

    ImGui::Text("State found:");
    ImGui::SameLine();
    ImGui::TextColored(
        found ? ImVec4(0,1,0,1) : ImVec4(1,0,0,1),
        found ? "TRUE" : "FALSE"
    );
}

void OptionsPanel::RenderEndFrame() const
{
    ImGui::SeparatorText("End frame");

    static auto eulerAngles = glm::vec3(0.f, 0.f, 0.f);

    const glm::vec3& startPos = controller.GetEndPosition();
    float coordinates[4] = { startPos.x, startPos.y, startPos.z };

    ImGui::Text("Position");
    if (ImGui::DragFloat3("##EndPosition", coordinates, 0.01f))
        controller.SetEndPosition(glm::vec3(coordinates[0], coordinates[1], coordinates[2]));

    coordinates[0] = Angle::FromRadians(eulerAngles.x).ToDegrees();
    coordinates[1] = Angle::FromRadians(eulerAngles.y).ToDegrees();
    coordinates[2] = Angle::FromRadians(eulerAngles.z).ToDegrees();

    ImGui::Text("Euler angles (XYZ)");
    if (ImGui::DragFloat3("##EndEulerAngles", coordinates, 0.1f)) {
        eulerAngles = glm::vec3(
            Angle::FromDegrees(coordinates[0]).ToRadians(),
            Angle::FromDegrees(coordinates[1]).ToRadians(),
            Angle::FromDegrees(coordinates[2]).ToRadians()
        );

        controller.SetEndOrientation(eulerAngles);
    }
}
