#pragma once
#include <iostream>
#include <vector>
#include <sstream>
#include "constants.h";
#include <SFML/Graphics.hpp>
#include <algorithm>
#ifndef mapGenerator
#define mapGenerator

static int p[512];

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




static void initPerlin() {
	std::srand(static_cast<unsigned int>(std::time(nullptr)));
	for (int i = 0; i < 256; ++i) {
		p[i] = p[i + 256] = rand() % 256;
	}
}

static std::vector<std::vector<TileType>> generateTerrain(int width, int height) {
	std::vector<std::vector<TileType>> terrainMap(height, std::vector<TileType>(width));

	for (int y = 0; y < height; ++y) {
		for (int x = 0; x < width; ++x) {
			double nx = x / double(width) - 0.5;
			double ny = y / double(height) - 0.5;
			double noise = perlin(10 * nx, 10 * ny);
			if (noise < -0.1) {
				terrainMap[y][x] = TileType::Rocks;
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
	std::vector<std::vector<TileType>> visualMapStructures;
public:
	void generateMap()
	{
		initPerlin();

		visualMap = generateTerrain(gameWidth, gameHeight);

		visualMapStructures = visualMap;
		visualMapEmpty = visualMap;
	}
	void add_structure_to_map(int x, int y, TileType type)
	{
		visualMap[x][y] = type;
		visualMapStructures[x][y] = type;
	}
	void add_planned_structure_to_map(int x, int y, TileType type)
	{
		visualMap[x][y] = type;
	}
	void destroy_structure_on_map(int x, int y) //Todo poresit aby mazani davalo puvodni texturu
	{
		visualMap[x][y] = visualMapEmpty[x][y];
		visualMapStructures[x][y] = visualMapEmpty[x][y];
	}
	void rewrite_AddChar(int i, int j, TileType type)
	{
		visualMap[i][j] = type;
	}
	void rewrite_RemoveChar(int i, int j)
	{
		visualMap[i][j] = visualMapStructures[i][j];
	}
	bool check_if_there_is_a_structure(int i, int j)
	{
		if (visualMap[i][j] != Grass &&visualMap[i][j]!= Rocks && visualMap[i][j]!= Tree)
		{
			return true;
		}
		return false;
	}
	std::vector<std::vector<TileType>> get_Visual_map() { return visualMap; }
	std::vector<std::vector<TileType>> get_VisualStructures_map() { return visualMapStructures; }
};
#endif