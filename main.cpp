#include <iostream>
#include "Layout.h"
#include "Node.h"
#include "Pathfinder.h"
#include <chrono>


int main() {
	std::tuple temp = Layout::GetWalkable(1);

	std::vector<uint8_t> grid = std::get<0>(temp);
	std::vector<std::string> maze = std::get<1>(temp);
	size_t numCols = std::get<2>(temp);
	size_t numRows = maze.size();

	if (numCols == 0 || numRows * numCols != grid.size()) {
		std::cerr << "Invalid grid dimensions: grid.size()=" << grid.size() << " numCols=" << numCols << "\n";
		return 1;
	}

	std::tuple endpoints = Node::GetStartEndNodes(std::make_tuple(1, 1), std::make_tuple(19, 25), grid, numCols);

	bool validEndpoints = std::get<0>(endpoints);
	Node startNode = std::get<1>(endpoints);
	Node endNode = std::get<2>(endpoints);

	if (!validEndpoints)
	{
		std::cerr << "Invalid start or end node.\n";
		return 1;
	}

	Pathfinder pf(grid.size() /  static_cast<size_t>(numCols), static_cast<size_t>(numCols), grid);

	auto start = std::chrono::high_resolution_clock::now();
	auto path = pf.FindPath(startNode, endNode);

	auto end = std::chrono::high_resolution_clock::now();
	auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);

	std::cout << "Pathfind time: " << duration.count() << " micros\n";

	if (path.empty())
	{
		std::cout << "No path found.\n";
	}
	else {
		for (const Node& node : path)
		{
			if (node.row >= 0 && node.col >= 0 &&
				static_cast<size_t>(node.row) < maze.size() &&
				static_cast<size_t>(node.col) < maze[static_cast<size_t>(node.row)].size())
			{
				maze[static_cast<size_t>(node.row)][static_cast<size_t>(node.col)] = '*';  // Mark path
			}
		}

		// Print the marked maze
		for (auto& line : maze)
		{
			std::cout << line << '\n';
		}
	}


	return 0;
}

