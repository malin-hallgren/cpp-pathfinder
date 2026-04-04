#pragma once
#include <ctime>
#include <vector>

class Node
{
public:
	int row{ -1 };
	int col{ -1 };

	bool isOpen{ false };
	bool isClosed{ false };
	bool isStart{ false };
	bool isEnd{ false };

	float g{ 0.0f };
	float h{ 0.0f };
	int parent{ -1 };

	void SetPosition(int r, int c) {
		row = r;
		col = c;
	}
	void SetStart(bool v = false ) { isStart = v;}
	void SetEnd(bool v = false) { isEnd = v; }
	float F() const{ return g + h; }

	static bool IsWalkable(const std::vector<uint8_t>& grid, int row, int col, size_t numCols);
	static inline size_t Index(size_t r, size_t c, size_t cols) { return r * cols + c; }

	static std::tuple<bool, Node, Node> GetStartEndNodes(std::tuple<int, int>, std::tuple<int, int>, const std::vector<uint8_t>& grid, size_t numCols);


};

