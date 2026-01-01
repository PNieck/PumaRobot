#include "simulation/views/visualization.hpp"

#include "imgui.h"


Visualization::Visualization(const char* windowName, const int xResolution, const int yResolution):
    windowName(windowName),
    framebuffer(xResolution, yResolution)
{
    glViewport(0, 0, xResolution, yResolution);
}


void Visualization::Render()
{
    glClear(GL_COLOR_BUFFER_BIT);

    ImGui::Begin(windowName);

    mouseIsOver = ImGui::IsWindowHovered();

    const uint64_t textureID = framebuffer.GetColorTextureId();
    const ImVec2 size = ImGui::GetContentRegionAvail();
    ImGui::Image(textureID, ImVec2{ size.x, size.y }, ImVec2(0.0f, 1.0f), ImVec2(1.0f, 0.0f));
    ImGui::End();
}
