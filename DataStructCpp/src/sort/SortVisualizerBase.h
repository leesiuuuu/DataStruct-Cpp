#pragma once

#include "../core/VisualizerBase.h"
#include <vector>

struct SortVisualizerBase : public VisualizerBase
{
    std::vector<int> data;
    int  i = 0, j = 0;
    int  m_minIndex  = 0;
    bool useMinIndex = false;

    virtual void Init(int count);
    void Init()   override { Init(50); }
    void Reset()  override;
    void Render(Renderer& r) override;
    virtual void Step() = 0;
};
