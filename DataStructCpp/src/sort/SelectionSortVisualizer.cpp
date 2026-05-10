#include "SelectionSortVisualizer.h"

void SelectionSortVisualizer::Step()
{
	if (state == VisualizerState::Done)
		return;

	if (j < data.size())
	{
		if (data[j] < data[m_minIndex])
			m_minIndex = j;
		j++;
	}
	else
	{
		std::swap(data[i], data[m_minIndex]);
		i++;
		j = i + 1;
		m_minIndex = i;
		if(i >= data.size() - 1)
			state = VisualizerState::Done;
	}
}
