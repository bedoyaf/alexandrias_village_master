#pragma once
#include <iostream>
#include <vector>
#include <sstream>
#include <random>
#include "map_generator.h"
#include "constants.h"
#include "villagers.h"
#include "villagers.h"

#ifndef Structures
#define Structures
struct Building
{
	int capacity = 5;
	int working = 0;
	//std::vector<std::shared_ptr<Villager>> workers;
	BuildingType type;
	int x;
	int y;

	Building(Map& map, int _x, int _y, BuildingType _type)
	{
		x = _x;
		y = _y;
		map.add_structure_to_map(x, y, millTile);
		type = _type;
	}
	Villager add_worker(std::shared_ptr<Villager> worker)
	{
		working++;
	}
	int produce()
	{
		return working;
	}
};

class Structures_Manager {
private:
	int aviableJobs = 0;
	int adding_structure = false;
	int locx;
	int locy;
	std::vector < Building> buildings;
	char currentChar;
	Job currentJob;
	BuildingType currentType;
private:
	void find_and_delete_building(int x, int y, Map& map, Villager_work& work) //TODO
	{
		for (auto it = buildings.begin();it != buildings.end();++it)
		{
			if (it->x == x && it->y == y)
			{
				for (int i = 0;i < it->working;++i)
				{
					work.add_villager(map);
				}
				map.destroy_structure_on_map(x, y);
				buildings.erase(it);
				return;
			}
		}
	}
	bool find_if_there_is_building(int x, int y)
	{
		for (auto it = buildings.begin();it != buildings.end();++it)
		{
			if (it->x == x && it->y == y)
			{

				return true;
			}
		}
		return false;
	}
public:
	void make_buildings_produce_resources(Resources& resources)
	{
		for (auto it = buildings.begin();it != buildings.end();++it)
		{
			if (it->type == Mill)
			{
				resources.add_food(it->produce());
			}
		}
	}
	void try_adding_structure(Map& map, char symbol,Job job, Villager_work& work, BuildingType type)
	{
		if (!adding_structure)
		{
			currentType=type;
			currentChar = symbol;
			currentJob = job;
			adding_structure = true;
			locx = generate_random_number_in_interval(0, gameHeight - 1);
			locy = generate_random_number_in_interval(0, gameWidth - 1);
			map.add_planned_structure_to_map(locx,locy,currentChar); //predelat aby to bralo podle tlacitka
		}
		else 
		{
			if (currentType == Destroy)
			{
				find_and_delete_building(locx,locy,map,work);
				map.rewrite_RemoveChar(locx, locy);
				adding_structure = false;
			}
			else 
			{
				if (!find_if_there_is_building(locx, locy))
				{
					adding_structure = false;
					Building building(map, locx, locy, currentType);
					aviableJobs += 5;
					buildings.push_back(building);
					auto it = buildings.end() - 1;
				    add_check_if_villagers_can_work(it,currentJob, aviableJobs, locx, locy, work);
					map.add_structure_to_map(locx, locy, currentChar);
				}
			}
		}
	}
	void check_if_buildings_needs_workers(Villager_work& work)
	{
		BuildingType type;
		for (auto it = buildings.begin();it != buildings.end();++it)
		{
			if (it->working <= it->capacity)
			{
				type = it->type;
				
				it->working+=add_check_if_villagers_can_work(it,currentJob, it->capacity-it->working, it->x,it->y, work);
			}
		}
	}
	
	void move_planned_structure(Map& map, int add1,int add2)
	{
		if (adding_structure)
		{
			int newlocx = locx + add1;
			int newlocy = locy + add2;
			if (newlocx >= 0 && newlocx < gameHeight && newlocy < gameWidth && newlocy >= 0)
			{
				map.rewrite_RemoveChar(locx, locy);
				map.rewrite_AddChar(newlocx, newlocy, currentChar);
				locx = newlocx;
				locy = newlocy;
			}
		}
	}

	int add_check_if_villagers_can_work(std::vector<Building>::iterator it,Job& newjob, int aviableJobs, int workx, int worky, Villager_work& work)
	{
		//std::cout << "hleda se prace" << aviableJobs<<std::endl;
		int givenjobs = 0;
		std::vector<Villager> villagers = work.get_villagers();
		for (int i = 0;i < villagers.size(); ++i)
		{
			if (!villagers[i].check_if_job_checks_out(newjob) && givenjobs < aviableJobs)
			{
				givenjobs++;
				villagers[i].give_job(newjob);
				Action find = FindWorkplace;
				villagers[i].change_Action(find);
				villagers[i].set_work_location(workx, worky);
				it->working++;
				//it->workers.push_back(std::shared_ptr<Villager>(&villagers[i], [](Villager*) {}));
				//std::cout << "nasel praci" << std::endl;
				//it->workers[0]->sadam = 2;
			}
			else if (givenjobs >= aviableJobs)
			{
				break;
			}
		}
		work.set_villagers(villagers);
		return givenjobs;
	}
};
#endif