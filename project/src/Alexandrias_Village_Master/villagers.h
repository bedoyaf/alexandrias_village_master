#include <iostream>
#include <vector>
#include <sstream>
#include <random>
#include "map_generator.h"
#include "constants.h";

#ifndef Villagers
#define Villagers

int generate_random_number_in_interval(int min, int max)
{
	std::random_device rd;   // Use random device to seed the generator
	std::mt19937 mt(rd());    // Mersenne Twister engine with a random seed

	// Define a uniform distribution (e.g., for integers between 1 and 100)
	std::uniform_int_distribution<int> dist(min, max);

	// Generate a random number
	return dist(mt);
}


class Villager
{
private:
	std::tuple <int, int> location;
	Actions action = Idle;
public:
	Villager(Map& map) {
		// Generate random x and y coordinates
		try {
			int randomX = generate_random_number_in_interval(0, gameHeight-1);  // Adjust the interval as needed
			int randomY = generate_random_number_in_interval(0, gameWidth-1);  // Adjust the interval as needed

			// Set the random location
			location = std::make_tuple(randomX, randomY);
			map.rewrite_AddChar(randomX, randomY, villagerChar);
		}
		catch (...)
		{
			int i;
		}
	}
	void take_action(Map& map)
	{
		if (action == Idle)
		{
			//find job
			int xy = generate_random_number_in_interval(0, 1);
			if (xy == 0)
			{
				int add = generate_random_number_in_interval(-1, 1);
				//int add;
				/*if (choose == 1)
				{
					add = -1;
				}
				else {
					add = 1;
				}*/
				std::tuple<int, int> newloc = std::make_tuple(get<0>(location) + add, get<1>(location));
				if (get<0>(newloc) >= 0 && get<0>(newloc) < gameHeight)
				{
					map.rewrite_RemoveChar(get<0>(location), get<1>(location));
					map.rewrite_AddChar(get<0>(newloc), get<1>(newloc), villagerChar);
					
					location = newloc;
				}
			}
			else
			{
				int add = generate_random_number_in_interval(-1, 1);
			//	int add;
				/*if (choose == 1)
				{
					add = -1;
				}
				else {
					add = 1;
				}*/
				std::tuple<int, int> newloc = std::make_tuple(get<0>(location), get<1>(location) + add);
				if (get<1>(newloc) >= 0 && get<1>(newloc) < gameWidth)
				{
					map.rewrite_RemoveChar(get<0>(location), get<1>(location));
					map.rewrite_AddChar(get<0>(newloc), get<1>(newloc), villagerChar);
					
					location = newloc;
				}
			}
		}
	}
};




class Villager_work
{
private:
	std::vector<Villager> villagers;
public:
	void villagers_action(Map& map)
	{
		for (int i = 0;i < villagers.size(); ++i)
		{
			villagers[i].take_action(map);
		}
	}
	void add_villager(Map& map)
	{
		villagers.push_back(map);
	}
};


#endif