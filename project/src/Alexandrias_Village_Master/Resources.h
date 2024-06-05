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
	Resources() = default;
	const int get_food() { return food; }
	void add_food(int add) { food += add; }
	const int get_wheat() { return wheat; }
	void add_wheat(int add) { wheat += add; }
	const int get_wood() { return wood; }
	void add_wood(int add) { wood += add; }
	const int get_stone() { return stone; }
	void add_stone(int add) { stone += add; }

	void make_bread(int add)
	{
		for (int i = 0; i < add;++i)
		{
			if (wheat >= 5)
			{
				wheat -= 5;
				food+=10;
			}
		}
	}
};



#endif