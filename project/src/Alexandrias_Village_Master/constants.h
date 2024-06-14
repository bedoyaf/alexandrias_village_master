#include <iostream>
#include <random>

#ifndef Const
#define Const  //just stored values so I can easily modigy them in one place
const int gameWidth = 60;
const int gameHeight = 30;
const int screenWidth = gameWidth+5;
const int screenHeight = gameHeight+5;

enum Action{ Idle, FindWorkplace,Work, WaitForDeletion};
enum Job { Unemployed, Miller, Farmer, Miner, Lumberjack };
enum BuildingType { Mill, Destroy, Select , Farm, Mine, LumberjackBuilding, NoBuilding};
enum GameState {Placing, Selecting, None};
enum TileType {VillagerTile, MillTile, DestroyTile, Grass, Rocks, Tree, MineTile, FarmTile, LumberjackTile, Empty};
enum Season {Spring, Summer, Autumn, Winter};

enum ResourceTypes{NoResource, WoodR, WheatR, StoneR, FoodR};
const Season seasons[4] = { Spring, Summer, Autumn, Winter };
const int seasonInterval = 15;

const int UnemployedCapacity = 0;
const int MillerCapacity = 5;
const int FarmerCapacity = 2;
const int MinerCapacity = 3;
const int LumberjackCapacity = 2;



const int MillPrice = 20;
const int FarmPrice = 10;
const int LumberjackPrice = 20;
const int MinePrice = 10;
const int villagerPrice = 5;

const int villagerHunger = 1;





#endif