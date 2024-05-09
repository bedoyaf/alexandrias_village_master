#include <iostream>
#include <vector>
#include <sstream>
#include <random>
#include "map_generator.h"
#include "constants.h";
#include "Resources.h"

#ifndef Villagers
#define Villagers




int generate_random_number_in_interval(int min, int max)
{
	std::random_device rd;
	std::mt19937 mt(rd());
	std::uniform_int_distribution<int> dist(min, max);
	return dist(mt);
}


class Villager
{
protected:
	//std::tuple <int, int> location;
	int locx, locy;
	Action action = Idle;
	int workx, worky;
	Job job = Unemployed;
public:
	Villager(Map& map) {
		// Generate random x and y coordinates
		int randomX = generate_random_number_in_interval(0, gameHeight - 1);  // Adjust the interval as needed
		int randomY = generate_random_number_in_interval(0, gameWidth - 1);  // Adjust the interval as needed

		// Set the random location
		//location = std::make_tuple(randomX, randomY);
		locx = randomX;
		locy = randomY;
		map.rewrite_AddChar(randomX, randomY, VillagerTile);

	}
	void take_action(Map& map, Resources& resources)
	{
		if (action == Idle)
		{
			int newlocx, newlocy;
			//find job
			int xy = generate_random_number_in_interval(0, 1);
			if (xy == 0)
			{
				int add = generate_random_number_in_interval(-1, 1);
				//	std::tuple<int, int> newloc = std::make_tuple(locx + add, locy);
				newlocx = locx + add;
				newlocy = locy;
				if (newlocx >= 0 && (newlocx) < gameHeight)
				{
					map.rewrite_RemoveChar(locx, locy);
					map.rewrite_AddChar(newlocx, newlocy, VillagerTile);

					//location = newloc;
					locx = newlocx;
					locy = newlocy;
				}
			}
			else
			{
				int add = generate_random_number_in_interval(-1, 1);
				newlocx = locx;
				newlocy = locy + add;
				//	std::tuple<int, int> newloc = std::make_tuple(get<0>(location), get<1>(location) + add);
				if (newlocy >= 0 && newlocy < gameWidth)
				{
					map.rewrite_RemoveChar(locx, locy);
					map.rewrite_AddChar(newlocx, newlocy, VillagerTile);

					locx = newlocx;
					locy = newlocy;
				}
			}
		}
		else if (action == FindWorkplace)
		{
			int newlocx = locx;
			int newlocy = locy;
			if (locx < workx)
			{
				newlocx++;
			}
			else if (locx > workx)
			{
				newlocx--;
			}
			else if (locy < worky)
			{
				newlocy++;
			}
			else if (locy > worky)
			{
				newlocy--;
			}
			else if (locy == worky && locx == workx)
			{
				action = Work;
			}
			if (newlocx != workx || newlocy != worky)
			{
				map.rewrite_RemoveChar(locx, locy);
				map.rewrite_AddChar(newlocx, newlocy, VillagerTile);
			}
			if (newlocx == workx && newlocy == worky)
			{
				map.rewrite_RemoveChar(locx, locy);
				action = Work;
			}
			locx = newlocx;
			locy = newlocy;

		}
		else if (action == Work)
		{
		}
	}
	void give_job(Job& newjob)
	{
		job = newjob;
	}
	void change_Action(Action& newaction)
	{
		action = newaction;
	}
	bool check_if_job_checks_out(Job& job2)
	{
		if (job == job2)
		{
			return true;
		}
		return false;
	}
	void set_work_location(int x, int y)
	{
		workx = x;
		worky = y;
	}
	Action get_action()
	{
		return action;
	}
	std::tuple<int, int> get_loc() {
		return std::make_pair(locx, locy);
	}
};

class Villager_work
{
private:
	Map& map;
	Resources& resources;
	std::vector<Villager> villagers;
	std::vector<size_t> indexes_to_erase;
public:
	Villager_work(Map& map_, Resources& resources_) :map(map_), resources(resources_) {}
	void villagers_action()
	{
		for (auto it = villagers.begin();it != villagers.end();++it)
		{
			
			if (it->get_action() == Work)
			{
				size_t index = std::distance(villagers.begin(), it);
				Action newaction = WaitForDeletion;
				it->change_Action(newaction);
				indexes_to_erase.push_back(index);
				std::sort(indexes_to_erase.begin(), indexes_to_erase.end(), std::greater<int>());
			}
			it->take_action(map, resources);
		}
		if (!Are_Villagers_FindingWorkPlace())
		{
			for (auto it = indexes_to_erase.begin(); it != indexes_to_erase.end(); ++it) {
				auto it2 = villagers.begin() + *it;
				villagers.erase(it2);
			}
			indexes_to_erase.clear();
		}
	}
/*	std::vector<Villager> villagers_get_any_villagers_that_came_to_work()
	{
		std::vector<Villager> workers;
		for (auto it = villagers.begin();it != villagers.end();++it)
		{

			if (it->get_action() == Work)
			{
				workers.push_back(*it);
			}
		}
		return workers;
	}*/
	bool Are_Villagers_FindingWorkPlace()
	{
		for (auto it = villagers.begin();it != villagers.end();++it)
		{
			if ((it->get_action() == FindWorkplace))
			{
				return true;
			}
		}
		return false;
	}
	void add_villager()
	{
		villagers.push_back(map);
	}

	std::vector<Villager> get_villagers()
	{
		return villagers;
	}
	void set_villagers(std::vector<Villager> _villagers)
	{
		villagers = _villagers;
	}

	size_t kill_villagers(size_t num)
	{
		size_t killed=0;
		std::vector<size_t> indexes_to_erase;
		for (auto it = villagers.begin(); it != villagers.end(); ++it)
		{
			if (it->get_action() == Idle && killed < num)
			{
				size_t index = std::distance(villagers.begin(), it);
				indexes_to_erase.push_back(index);
				killed++;
			}
		}
		for (auto it = indexes_to_erase.rbegin(); it != indexes_to_erase.rend(); ++it) {
			auto it2 = villagers.begin() + *it;
			std::tuple<int, int> loc = it2->get_loc();
			map.rewrite_RemoveChar(std::get<0>(loc),std::get<1>(loc));
			villagers.erase(it2);
		}
		return num - killed;
	}
	size_t get_number_of_Idle_villagers()
	{
		size_t num=0;
		for (auto it = villagers.begin(); it != villagers.end(); ++it)
		{
			if (it->get_action() == Idle)
			{
				num++;
			}
		}
		return num;
	}
};


#endif