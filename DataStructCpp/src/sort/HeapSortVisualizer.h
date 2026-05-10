#pragma once

#include "../sort/SortVisualizerBase.h"

struct HeapSortVisualizer : public SortVisualizerBase
{
	int phase = 1;

	HeapSortVisualizer() { name = "Heap Sort"; }

	void Step() override;
	void Init(int count) override
	{
		SortVisualizerBase::Init(count);
		phase = 1;
	}

private:
	void SiftDown(int root, int end);
};

