#include "HeapSortVisualizer.h"

void HeapSortVisualizer::Step()
{
	if (state == VisualizerState::Done)
		return;
	
	int n = (int)data.size();

	if (phase == 1)
	{
		// i가 초기값(0)이면 n/2-1로 세팅
		if(i == 0 && j == 0)
			i = n / 2 - 1;
		
		SiftDown(i, n);
		i--;

		if (i < 0)
		{
			phase = 2;
			i = n - 1;
		}
	}
	else
	{
		std::swap(data[0], data[i]);
		SiftDown(0, i);
		i--;
		if (i <= 0)
			state = VisualizerState::Done;
	}
	
}

void HeapSortVisualizer::SiftDown(int root, int end)
{
	while (true)
	{
		int largest = root;
		int left = 2 * root + 1;
		int right = 2 * root + 2;

		if(left < end && data[left] > data[largest])
			largest = left;
		if(right < end && data[right] > data[largest])
			largest = right;
		if(largest == root)
			break;

		std::swap(data[root], data[largest]);
		j = largest;
		root = largest;
	}
}
