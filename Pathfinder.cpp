#include "Pathfinder.h"
#include <set>
#include <cmath>
#include <iostream>


std::vector<Node> Pathfinder::FindPath(const Node& startNode, const Node& endNode)
{
	std::priority_queue<Node, std::vector<Node>, Pathfinder::NodeComparator> openSet;

	std::vector<std::vector<float>> bestF(rows, std::vector<float>(cols, std::numeric_limits<float>::max()));
	std::vector<std::vector<uint8_t>> closedSet(rows, std::vector<uint8_t>(cols, false));
	std::vector<std::vector<std::pair<int, int>>> parent(rows, std::vector<std::pair<int, int>>(cols, { -1, -1 }));

	Node start = startNode;
	start.g = 0.0f;
	start.h = Manhattan(start.row, endNode.row, start.col, endNode.col);
	openSet.push(start);

	if (start.row >= 0 && start.col >= 0 && static_cast<size_t>(start.row) < rows && static_cast<size_t>(start.col) < cols)
	{
		bestF[static_cast<size_t>(start.row)][static_cast<size_t>(start.col)] = 0.0f;
	}

	bool foundPath = false;

	while (!openSet.empty())
	{
		Node current = openSet.top();
		openSet.pop();

		int r = current.row;
		int c = current.col;

		if (r == endNode.row && c == endNode.col)
		{
			foundPath = true;
			break; // Path found
		}

		if (current.g > bestF[static_cast<size_t>(r)][static_cast<size_t>(c)])
		{
			continue; // Skip if we already have a better path to this node
		}
		if (closedSet[static_cast<size_t>(r)][static_cast<size_t>(c)] == 1)
		{
			continue; // Skip if already evaluated
		}

		closedSet[static_cast<size_t>(r)][static_cast<size_t>(c)] = 1;

		for (std::pair<int, int> neighbour : NEIGHBOR_OFFSETS)
		{
			int nr = r + neighbour.first;
			int nc = c + neighbour.second;

			if (!Node::IsWalkable(grid, nr, nc, cols))
			{
				continue;
			}

			
			if (closedSet[static_cast<size_t>(nr)][static_cast<size_t>(nc)] == 1)
			{
				continue;
			}


			if (closedSet[static_cast<size_t>(nr)][static_cast<size_t>(nc)] == 0)
			{
				float tentativeG = current.g + COST; //if we want diags ceck nr !=0/ nc!=0 and add sqrt(2) instead of 1
				if (tentativeG < bestF[static_cast<size_t>(nr)][static_cast<size_t>(nc)])
				{
					bestF[static_cast<size_t>(nr)][static_cast<size_t>(nc)] = tentativeG;
					parent[static_cast<size_t>(nr)][static_cast<size_t>(nc)] = { r, c };
					Node neighborNode;
					neighborNode.SetPosition(nr, nc);
					neighborNode.g = tentativeG;
					neighborNode.h = Manhattan(nr, endNode.row, nc, endNode.col);
					openSet.push(neighborNode);
				}
			}
		}
	}


	if (!foundPath)
	{
		return {}; //No path found
	}

	std::vector<Node> path;
	int cr = endNode.row;
	int cc = endNode.col;
	while (cr != -1 && cc != -1)
	{
		Node n;
		n.SetPosition(cr, cc);
		path.push_back(n);
		auto [pr, pc] = parent[static_cast<size_t>(cr)][static_cast<size_t>(cc)];
		cr = pr;
		cc = pc;
	}

	std::reverse(path.begin(), path.end());
	return path;
}


	

