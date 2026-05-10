#include "QuickSortVisualizer.h"

void QuickSortVisualizer::Init(int count)
{
	SortVisualizerBase::Init(count);
	while (!m_stack.empty()) m_stack.pop();
	m_stack.push({ 0, (int)data.size() - 1 });
	m_pivot = -1;
	m_partitioning = false;
}

void QuickSortVisualizer::Step()
{
	if (state == VisualizerState::Done) return;

	if (!m_partitioning)
	{
		while(!m_stack.empty() && m_stack.top().first >= m_stack.top().second)
			m_stack.pop();

		if (m_stack.empty()) 
		{
			state = VisualizerState::Done;
			return;
		}

		auto [low, high] = m_stack.top();
		m_stack.pop();
		m_low = low;
		m_high = high;
		m_pivot = high;
		i = low - 1;
		j = low;
		m_partitioning = true;
	}
	else
	{
		if (j < m_high)
		{
			if(data[j] < data[m_pivot])
			{
				++i;
				std::swap(data[i], data[j]);
			}
			++j;
		}
		else
		{
			std::swap(data[i + 1], data[m_pivot]);
			m_pivot = i + 1;

			m_stack.push({ m_low, m_pivot - 1 });
			m_stack.push({ m_pivot + 1, m_high });
			m_partitioning = false;
		}
	}
}
