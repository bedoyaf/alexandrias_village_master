#pragma once
#ifndef ResourcesDef
#define ResourcesDef
#include <iostream>
#include <vector>
#include <sstream>
#include "constants.h";

class Resources {
private:
	int food=0;
public:
	Resources() = default;
	int get_food() { return food; }
	void add_food(int add) { food += add; }
//	void set_selected_building(Building& building) { current_building=building; } //reference?
};



#endif