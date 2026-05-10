#pragma once

#include "../sort/SortVisualizerBase.h"

struct InsertionSortVisualizer : public SortVisualizerBase
{
	InsertionSortVisualizer() { name = "Insertion Sort"; }
	void Step() override;
};

