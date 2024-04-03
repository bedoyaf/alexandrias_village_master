#include <iostream>


#ifndef Const
#define Const
const int gameWidth = 60;
const int gameHeight = 30;
const int screenWidth = gameWidth+5;
const int screenHeight = gameHeight+5;
const char villagerChar = 'R';
const char emptyTile = '.';
const char millTile = 'M';
const char destroyTile = 'D';
enum Action{ Idle, FindWorkplace,Work};
enum Job { Unemployed, Baker };
enum BuildingType { Mill, Destroy };
#endif