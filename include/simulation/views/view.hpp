#pragma once

#include "dockingSpace.hpp"
#include "optionsPanel.hpp"
#include "visualizationManager.hpp"


class MainController;


class View {
public:
    explicit View(MainController& controller);

    void Render();

    void RotateCamera(const float x, const float y)
        { visualizationManager.RotateCamera(x, y); }

    [[nodiscard]]
    glm::vec3 GetCameraPosition() const
        { return visualizationManager.GetCameraPosition(); }

    void SetCameraPosition(const glm::vec3& position)
        { visualizationManager.SetCameraPosition(position); }

    [[nodiscard]]
    bool MouseOverVisualization() const
        { return visualizationManager.IsMouseOver(); }

private:
    DockingSpace dockingSpace;
    OptionsPanel optionsPanel;
    VisualizationManager visualizationManager;
};
