#pragma once
#ifndef ResourcesDef
#define ResourcesDef
#include <iostream>
#include <vector>
#include <sstream>
#include "constants.h";

class Resources {
private:
	int wheat = 20;
	int food=200;
	int stone = 20;
	int wood = 20;
public:
	Resources() = default;
	int get_food() { return food; }
	void add_food(int add) { food += add; }
	int get_wheat() { return wheat; }
	void add_wheat(int add) { wheat += add; }
	int get_wood() { return wood; }
	void add_wood(int add) { wood += add; }
	int get_stone() { return stone; }
	void add_stone(int add) { stone += add; }

	void make_bread(int add)
	{
		for (int i = 0; i < add;++i)
		{
			if (wheat >= 5)
			{
				wheat -= 5;
				food++;
			}
		}
	}
//	void set_selected_building(Building& building) { current_building=building; } //reference?
};



#endif