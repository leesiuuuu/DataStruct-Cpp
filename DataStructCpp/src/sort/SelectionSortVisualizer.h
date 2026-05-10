#pragma once

#include "../sort/SortVisualizerBase.h"

struct SelectionSortVisualizer : public SortVisualizerBase
{
	SelectionSortVisualizer() { useMinIndex = true; name = "Selection Sort"; }
	void Step() override;
};

