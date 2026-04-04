#include "Node.h"
#include <tuple>

bool Node::IsWalkable(const std::vector<uint8_t>& grid, int row, int col, size_t numCols)
{
	if (row < 0 || col < 0)
	{
		return false;
	}
	if (grid.empty() || numCols == 0)
	{
		return false;
	}

	size_t numRows = grid.size() / numCols;
	if (static_cast<size_t>(row) >= numRows || static_cast<size_t>(col) >= numCols)
	{
		return false;
	}

	size_t idx = Node::Index(static_cast<size_t>(row), static_cast<size_t>(col), static_cast<size_t>(numCols));

	if (idx >= grid.size())
	{
		return false;
	}

	return grid[idx] == 1;
}

std::tuple<bool, Node, Node> Node::GetStartEndNodes(std::tuple<int, int> start, std::tuple<int, int> end, const std::vector<uint8_t>& grid, size_t numCols)
{
	Node startNode;
	Node endNode;

	if (Node::IsWalkable(grid, get<0>(start), get<1>(start), numCols))
	{
		startNode.SetPosition(get<0>(start), get<1>(start));
		startNode.SetStart(true);
	}

	if (Node::IsWalkable(grid, get<0>(end), get<1>(end), numCols))
	{
		endNode.SetPosition(get<0>(end), get<1>(end));
		endNode.SetEnd(true);
	}

	bool isValid = (startNode.isStart && endNode.isEnd) && !((startNode.row == endNode.row) && (startNode.col == endNode.col));

	return std::make_tuple(isValid, startNode, endNode);
}

