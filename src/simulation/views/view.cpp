#include "simulation/views/view.hpp"


View::View(MainController &controller):
    optionsPanel(controller),
    visualizationManager(controller, 1280, 720)
{
}


void View::Render()
{
    dockingSpace.Render();
    optionsPanel.Render();
    visualizationManager.Render();
}
