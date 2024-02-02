#include <iostream>
#include <vector>
#include <sstream>
#include "constants.h";

#ifndef mapGenerator
#define mapGenerator

class Map {
private:
	std::vector<std::vector<char>> visualMap;
	std::vector<std::vector<char>> visualMapEmpty;
public:
	void generateMap()
	{
		for (int i = 0;i < gameHeight;++i)
		{
			std::vector<char> temp;
			for (int j = 0;j < gameWidth;++j)
			{
				temp.push_back(emptyTile);
			}
			visualMap.push_back(temp);
		}
		add_structure_to_map(10, 10, 3, 'M');
		visualMapEmpty = visualMap;
	}
	void printMap()
	{
		for (int i = 0;i < gameHeight;++i)
		{
			std::stringstream ss;
			for (int j = 0;j < gameWidth;++j)
			{
				ss << visualMap[i][j];
			}
			std::cout << ss.str();
			std::cout << std::endl;
		}
		std::cout << std::flush;
	}
	void add_structure_to_map(int x, int y, int length, char sym)
	{
		for (int i = x;i < x+length;++i)
		{
			for (int j = y;j < y+length;++j)
			{
				visualMap[i][j]=sym;
			}
		}
	}
	void rewrite_AddChar(int i, int j, char c)
	{
		visualMap[i][j] = c;
	}
	void rewrite_RemoveChar(int i, int j)
	{
		visualMap[i][j] = visualMapEmpty[i][j];
	}
};




#endif