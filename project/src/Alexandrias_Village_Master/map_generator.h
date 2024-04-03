#pragma once
#include <iostream>
#include <vector>
#include <sstream>
#include "constants.h";
#include <SFML/Graphics.hpp>
#include <algorithm>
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
		//add_structure_to_map(10, 10, 3, 'M');
		visualMapEmpty = visualMap;
	}
	/*void add_structure_to_map(int x, int y, int length, char sym)
	{
		for (int i = x;i < x+length;++i)
		{
			for (int j = y;j < y+length;++j)
			{
				visualMap[i][j]=sym;
			}
		}
	}*/
	void add_structure_to_map(int x, int y, char sym)
	{
		visualMap[x][y] = sym;
		visualMapEmpty[x][y] = sym;
	}
	void add_planned_structure_to_map(int x, int y, char sym)
	{
		visualMap[x][y] = sym;
	}
	void destroy_structure_on_map(int x, int y)
	{
		visualMap[x][y] = emptyTile;
		visualMapEmpty[x][y] = emptyTile;
	}
	void rewrite_AddChar(int i, int j, char c)
	{
		visualMap[i][j] = c;
	}
	void rewrite_RemoveChar(int i, int j)
	{
		visualMap[i][j] = visualMapEmpty[i][j];
	}
	bool check_if_there_is_a_structure(int i, int j)
	{
		if (visualMap[i][j] != '.')
		{
			return true;
		}
		return false;
	}
	std::vector<std::vector<char>> get_Visual_map() { return visualMap; }
};




#endif