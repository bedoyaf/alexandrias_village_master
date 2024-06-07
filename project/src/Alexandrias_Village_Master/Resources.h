#pragma once
#ifndef ResourcesDef
#define ResourcesDef
#include <iostream>
#include <vector>
#include <sstream>
#include "constants.h"

class Resources {
private:
	int wheat = 80;
	int food=200;
	int stone = 80;
	int wood = 80;
public:
	Resources();
	const int get_food();
	void add_food(int add);
	const int get_wheat();
	void add_wheat(int add);
	const int get_wood();
	void add_wood(int add);
	const int get_stone();
	void add_stone(int add);
	void make_bread(int add);
};



#endif