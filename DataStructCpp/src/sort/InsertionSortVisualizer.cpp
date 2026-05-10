#include "InsertionSortVisualizer.h"

void InsertionSortVisualizer::Step()
{
	if (state == VisualizerState::Done)
		return;
	if (j > 0 && data[j - 1] > data[j])
	{
		std::swap(data[j - 1], data[j]);
		j--;
	}
	else
	{
		i++;
		j = i;
		if (i >= data.size())
			state = VisualizerState::Done;
	}
}
