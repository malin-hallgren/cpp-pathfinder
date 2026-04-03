#include "Node.h"

bool Node::IsWalkable(const std::vector<uint8_t>& grid, int row, int col, int numCols)
{
	if (row < 0 || col < 0)
	{
		return false;
	}
	if (numCols == 0)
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

std::tuple<bool, Node, Node> Node::GetStartEndNodes(std::tuple<int, int> start, std::tuple<int, int> end, const std::vector<uint8_t>& grid, int numCols)
{
	Node startNode;
	Node endNode;
	//bool validStart = IsWalkable(grid, get<0>(start), get<1>(start), numCols);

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

	bool isValid = !((startNode.row == endNode.row) && (startNode.col == endNode.col));

	return std::make_tuple(isValid, startNode, endNode);
}

