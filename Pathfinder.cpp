#include "Pathfinder.h"
#include <set>
#include <cmath>
#include <iostream>


std::vector<Node> Pathfinder::FindPath(const Node& startNode, const Node& endNode)
{
	// Comparator: sort by f value (lower f = higher priority)
	auto cmp = [](const Node& a, const Node& b) {
		return a.F() > b.F();  // reverse: min-heap
		};

	std::priority_queue<Node, std::vector<Node>, decltype(cmp)> openSet(cmp);

	std::vector<std::vector<float>> bestF(rows, std::vector<float>(cols, std::numeric_limits<float>::max()));
	std::vector<std::vector<bool>> closedSet(rows, std::vector<bool>(cols, false));
	std::vector<std::vector<std::pair<int, int>>> parent(rows, std::vector<std::pair<int, int>>(cols, { -1, -1 }));

	Node start = startNode;
	start.g = 0.0f;
	start.h = Manhattan(start.row, endNode.row, start.col, endNode.col);
	openSet.push(start);

	bool foundPath = false;

	while (!openSet.empty())
	{
		Node current = openSet.top();
		openSet.pop();

		int r = current.row;
		int c = current.col;


		if (current.g > bestF[static_cast<size_t>(r)][static_cast<size_t>(c)])
		{
			continue; // Skip if we already have a better path to this node
		}
		if (closedSet[static_cast<size_t>(r)][static_cast<size_t>(c)])
		{
			continue; // Skip if already evaluated
		}

		closedSet[static_cast<size_t>(r)][static_cast<size_t>(c)] = true;

		for (std::pair<int, int> neighbour : NEIGHBOR_OFFSETS)
		{
			int nr = r + neighbour.first;
			int nc = c + neighbour.second;


			if (!Node::IsWalkable(grid, nr, nc, static_cast<int>(cols)))
			{
				continue;
			}

			
			if (closedSet[static_cast<size_t>(nr)][static_cast<size_t>(nc)])
			{
				continue;
			}


			if (nr == endNode.row && nc == endNode.col)
			{
				parent[static_cast<size_t>(nr)][static_cast<size_t>(nc)] = { r, c };
				foundPath = true;

				//visualizer goes here
				break;
			}

			if (!closedSet[static_cast<size_t>(nr)][static_cast<size_t>(nc)])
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

