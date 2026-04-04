#pragma once
#include <string>
#include <vector>
#include <array>


class Layout
{
	public:
		static std::array<std::vector<std::string>, 4> mazes;
		static std::vector<std::string>& SelectMaze(int selector);
		static std::tuple <std::vector<uint8_t>, std::vector<std::string>, size_t> GetWalkable(int selector);
};

