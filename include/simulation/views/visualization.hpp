#pragma once

#include "visualization/framebuffer.hpp"


class Visualization {
public:
    Visualization(const char* windowName, int xResolution, int yResolution);

    void Render();

    void SetAsDrawTarget() const
        { framebuffer.Use(); }

    static void ResetDrawTarget()
        { Framebuffer::UseDefault(); }

    [[nodiscard]]
    bool IsMouseOverWindow() const
        { return mouseIsOver; }

private:
    const char* windowName;
    bool mouseIsOver = false;

    Framebuffer framebuffer;
};
