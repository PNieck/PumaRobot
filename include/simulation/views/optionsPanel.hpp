#pragma once


class MainController;


class OptionsPanel {
public:
    explicit OptionsPanel(MainController& controller);

    void Render() const;

    static const char* WindowName()
        { return "Options"; }

private:
    MainController& controller;

    void RenderStartStopButton(bool simRuns) const;
    void RenderRobotParams() const;
    void RenderRobotState() const;
    void RenderStartFrame() const;
    void RenderEndFrame() const;
};
