#pragma once
#include <iostream>
#include <vector>
#include <sstream>
#include "constants.h";
#include <SFML/Graphics.hpp>
#include <algorithm>
#ifndef mapGenerator
#define mapGenerator

// Initialize permutation table
static int p[512];

// Define Perlin noise functions
static double interpolate(double a, double b, double t) {
	return (1 - t) * a + t * b;
}

static double fade(double t) {
	return t * t * t * (t * (t * 6 - 15) + 10);
}

static double grad(int hash, double x, double y) {
	int h = hash & 15;
	double u = h < 8 ? x : y;
	double v = h < 4 ? y : h == 12 || h == 14 ? x : 0;
	return ((h & 1) == 0 ? u : -u) + ((h & 2) == 0 ? v : -v);
}

static double perlin(double x, double y) {
	int X = (int)floor(x) & 255;
	int Y = (int)floor(y) & 255;
	x -= floor(x);
	y -= floor(y);
	double u = fade(x);
	double v = fade(y);
	int A = p[X] + Y, AA = p[A], AB = p[A + 1],
		B = p[X + 1] + Y, BA = p[B], BB = p[B + 1];
	return interpolate(interpolate(grad(p[AA], x, y),
		grad(p[BA], x - 1, y), u),
		interpolate(grad(p[AB], x, y - 1),
			grad(p[BB], x - 1, y - 1), u), v);
}

// Initialize permutation table


static void initPerlin() {
	std::srand(static_cast<unsigned int>(std::time(nullptr)));
	for (int i = 0; i < 256; ++i) {
		p[i] = p[i + 256] = rand() % 256;
	}
}

// Generate 2D vector of terrain enums using Perlin noise
static std::vector<std::vector<TileType>> generateTerrain(int width, int height) {
	std::vector<std::vector<TileType>> terrainMap(height, std::vector<TileType>(width));

	// Generate Perlin noise map
	for (int y = 0; y < height; ++y) {
		for (int x = 0; x < width; ++x) {
			double nx = x / double(width) - 0.5;
			double ny = y / double(height) - 0.5;
			double noise = perlin(10 * nx, 10 * ny);
			// Determine terrain type based on noise value
			if (noise < -0.1) {
				terrainMap[y][x] = TileType::Stone;
			}
			else if (noise < 0.3) {
				terrainMap[y][x] = TileType::Grass;
			}
			else {
				terrainMap[y][x] = TileType::Tree;
			}
		}
	}

	return terrainMap;
}



class Map {
private:
	std::vector<std::vector<TileType>> visualMap;
	std::vector<std::vector<TileType>> visualMapEmpty;
public:
	void generateMap()
	{
		/*for (int i = 0;i < gameHeight;++i)
		{
			std::vector<TileType> temp;
			for (int j = 0;j < gameWidth;++j)
			{
				temp.push_back(Grass);
			}
			visualMap.push_back(temp);
		}


		//add_structure_to_map(10, 10, 3, 'M');*/

		initPerlin();


		int width = gameWidth;
		int height = gameHeight;

		visualMap = generateTerrain(width, height);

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
	void add_structure_to_map(int x, int y, TileType type)
	{
		visualMap[x][y] = type;
		visualMapEmpty[x][y] = type;
	}
	void add_planned_structure_to_map(int x, int y, TileType type)
	{
		visualMap[x][y] = type;
	}
	void destroy_structure_on_map(int x, int y) //Todo poresit aby mazani davalo puvodni texturu
	{
		visualMap[x][y] = Grass;
		visualMapEmpty[x][y] = Grass;
	}
	void rewrite_AddChar(int i, int j, TileType type)
	{
		visualMap[i][j] = type;
	}
	void rewrite_RemoveChar(int i, int j)
	{
		visualMap[i][j] = visualMapEmpty[i][j];
	}
	bool check_if_there_is_a_structure(int i, int j)
	{
		if (visualMap[i][j] != Grass)
		{
			return true;
		}
		return false;
	}
	std::vector<std::vector<TileType>> get_Visual_map() { return visualMap; }
	std::vector<std::vector<TileType>> get_VisualEmpty_map() { return visualMapEmpty; }
};




#endif