#include "BubbleSortVisualizer.h"

void BubbleSortVisualizer::Step()
{
	if (state == VisualizerState::Done)
		return;
	if (data[j] > data[j + 1])
		std::swap(data[j], data[j + 1]);
	++j;
	if (j >= data.size() - 1 - i)
	{
		j = 0;
		i++;
		if (i >= data.size() - 1)
			state = VisualizerState::Done;
	}
}
