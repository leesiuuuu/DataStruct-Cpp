#pragma once

#include "Renderer.h"

enum class VisualizerState { Idle, Playing, Done };

struct VisualizerBase
{
    const char*     name  = "None";
    VisualizerState state = VisualizerState::Idle;

    virtual void Init()              = 0;
    virtual void Step()              = 0;
    virtual void Reset()             = 0;
    virtual void Render(Renderer& r) = 0;
};
