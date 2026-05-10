#pragma once

#include "../sort/SortVisualizerBase.h"
#include <stack>

struct QuickSortVisualizer : public SortVisualizerBase
{
	std::stack<std::pair<int, int>> m_stack;
	int m_pivot = -1;

	QuickSortVisualizer() { name = "Quick Sort"; }
	void Init(int count) override;
	void Step() override;

private:
	int m_low = 0, m_high = 0;
	bool m_partitioning = false; // 분할 여부 확인
};

