#pragma once

#include "../sort/SortVisualizerBase.h"

struct BubbleSortVisualizer : public SortVisualizerBase
{
	BubbleSortVisualizer() { name = "Bubble Sort"; }
	void Step() override;
};

