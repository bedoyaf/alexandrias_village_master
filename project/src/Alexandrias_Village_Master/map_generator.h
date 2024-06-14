#pragma once
#include "constants.h"
#include <vector>






class Map {
private:
    std::vector<std::vector<TileType>> visualMap;
    std::vector<std::vector<TileType>> visualMapEmpty;
    std::vector<std::vector<TileType>> visualMapStructures;
private:
    //perlin noise functions
    static std::vector<std::vector<TileType>> generateTerrain(int width, int height);
    static int p[512];
    static double interpolate(double a, double b, double t);
    static double fade(double t);
    static double grad(int hash, double x, double y);
    static double perlin(double x, double y);
    static void initPerlin();
public:
    Map();

    void generateMap();//initial generation

    //helper function 
    void add_structure_to_map(int x, int y, TileType type);
    void add_planned_structure_to_map(int x, int y, TileType type);
    void destroy_structure_on_map(int x, int y);
    void rewrite_AddTile(int i, int j, TileType type);
    void rewrite_RemoveTile(int i, int j);
    bool check_if_there_is_a_structure(int i, int j);
    std::vector<std::vector<TileType>> get_Visual_map();
    std::vector<std::vector<TileType>> get_VisualStructures_map();
};
