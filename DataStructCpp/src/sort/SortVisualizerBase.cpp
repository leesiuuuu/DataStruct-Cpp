#include "SortVisualizerBase.h"

void SortVisualizerBase::Init(int count)
{
    data.resize(count);
    for (int k = 0; k < count; ++k)
        data[k] = rand() % 300 + 20;
    i = 0; j = 0;
    state = VisualizerState::Idle;
}

void SortVisualizerBase::Reset()
{
    Init(static_cast<int>(data.size()));
}

void SortVisualizerBase::Render(Renderer& r)
{
    float barWidth = 1280.0f / data.size();
    for (int k = 0; k < (int)data.size(); ++k)
    {
        float x = k * barWidth;
        float h = (float)data[k];
        float y = 600.0f - h;

        bool isActive = (k == j || k == j + 1);
        bool isMin    = useMinIndex && (k == m_minIndex);

        float red   = 1.0f;
        float green = isMin ? 1.0f : (isActive ? 0.0f : 1.0f);
        float blue  = isActive ? 0.0f : (isMin ? 0.0f : 1.0f);

        r.DrawRect(x, y, barWidth - 1, h, red, green, blue, 1.0f);
    }
    r.Flush();
}
