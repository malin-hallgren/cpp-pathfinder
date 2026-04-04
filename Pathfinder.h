#pragma once
#include <vector>
#include <queue>
#include <cstdint>
#include "Node.h"

class Pathfinder
{
private:
	static constexpr int NUM_NEIGHBORS = 4;
	static constexpr std::pair<int, int> NEIGHBOR_OFFSETS[NUM_NEIGHBORS] = {
		{-1, 0}, // Up
		{1, 0},  // Down
		{0, -1}, // Left
		{0, 1}   // Right
	};

	static constexpr float COST = 1.0f;

	size_t rows;
	size_t cols;
	const std::vector<uint8_t>& grid;

public: 
	Pathfinder(size_t r, size_t c, const std::vector<uint8_t>& g) : rows(r), cols(c), grid(g) {}

	static float Manhattan(int r1, int r2, int c1, int c2)
	{
		return static_cast<float>(abs(r1 - r2) + abs(c1 - c2));
	}

	std::vector<Node> FindPath(const Node& startNode, const Node& endNode);

	bool InRange(size_t row, size_t col) const
	{
		return (row < rows && col < cols);
	}

	struct NodeComparator
	{
		bool operator()(const Node& a, const Node& b) const
		{
			if (a.F() == b.F())
			{
				return a.h > b.h; // Tie-breaker: prefer nodes with lower h, closer to goal
			}
			return a.F() > b.F(); // Min-heap based on F score
		}
	};
};

