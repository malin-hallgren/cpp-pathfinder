#include "Layout.h"
#include <stdexcept>
#include <cstdint>

#include <iostream>

std::array<std::vector<std::string>, 4> Layout::mazes = { {
	{
		"----------------",
		"|     |        |",
		"| ---- ---- |  |",
		"|      |    |  |",
		"| ---- | ----  |",
		"| |    |       |",
		"| | ---- ----  |",
		"| |        |   |",
		"| ---- | ----  |",
		"|    | |       |",
		"| -- | ---- -- |",
		"|    |         |",
		"| ---- ----  - |",
		"|              |",
		"| ----    ---- |",
		"----------------"},
	{
		"-----------------------------------------",
		"|                                       |",
		"| ------------------------------------- |",
		"| |     |       |       |       |     | |",
		"| | --- | ----- | ---   | ----- | --- | |",
		"| | |   |     | |   |   |     | |   | | |",
		"| | | ------- | --- | ------- | --- | | |",
		"| | |         |     |         |     | | |",
		"| | --------- ------- --------- --- | | |",
		"| |       |       |       |       | | | |",
		"| ------- | ----- | ----- | ----- | | | |",
		"|       | |     | |     | |     | |   | |",
		"| ----- | ----- | | --- | | --- | ----- |",
		"|     |       | | |   | | |   | |     | |",
		"| --- --------- | | --- | | --- | --- | |",
		"|   |           | |     | |     |   | | |",
		"| | ------------- ------- ------- | | | |",
		"| |             |               | | | | |",
		"| ------------- | ------------- | | | | |",
		"|               |               |     | |",
		"-----------------------------------------"}
	//{
	//	"----------------",
	//	"|              |",
	//	"| -- ---- ---- |",
	//	"|    |    |    |",
	//	"| -- | -- | -- |",
	//	"|    | |  |    |",
	//	"|    - | ----  |",
	//	"| | -- |       |",
	//	"| |    ---- -- |",
	//	"| |       |    |",
	//	"| ---- -- | -- |",
	//	"|       | |    |",
	//	"| -- ----- - --|",
	//	"|              |",
	//	"| ----    ---- |",
	//	"----------------"},
	//{
	//	"----------------",
	//	"|              |",
	//	"| -- ---- ---- |",
	//	"|    |    |    |",
	//	"| -- | -- | -- |",
	//	"|    | |  |    |",
	//	"|    - | ----  |",
	//	"| | -- |       |",
	//	"| |    ---- -- |",
	//	"| |       |    |",
	//	"| ---- -- | -- |",
	//	"|       | |    |",
	//	"| -- ----- - --|",
	//	"|              |",
	//	"| ----    ---- |",
	//	"----------------"}
} };


std::vector<std::string>& Layout::SelectMaze(int selector) {
	int numMazes = sizeof(Layout::mazes) / sizeof(Layout::mazes[0]);
	if (selector < 0 || selector > numMazes)
	{
		throw std::out_of_range("Selector out of range");
	}

	auto& maze = Layout::mazes[static_cast<size_t>(selector)];

	return maze;
}

std::tuple <std::vector<uint8_t>, std::vector<std::string>, size_t> Layout::GetWalkable(int selector) {
	auto& lines = Layout::SelectMaze(selector);

	size_t rows = lines.size();
	size_t cols = { 0 };

	for (auto const& line : lines)
	{
		cols = std::max(cols, line.size());
	}

	for (auto& line : lines) {
		if (line.size() < cols) {
			line.resize(cols, ' ');  // Pad with spaces to max width
		}
	}

	std::vector<uint8_t> walkableMap(rows * cols, 0);

	for (size_t r = 0; r < rows; r++)
	{
		for (size_t c = 0; c < cols; c++)
		{
			char coordinate = lines[r][c];
			walkableMap[r * cols + c] = (coordinate == ' ') ? 1 : 0;
		}
	}

	return std::make_tuple(walkableMap, lines, static_cast<int>(cols));
}
