#pragma once
#include <iostream>
#include <vector>
#include <sstream>
#include <random>
#include "map_generator.h"
#include "constants.h"
#include "villagers.h"
#include <tuple>
#ifndef Structures
#define Structures
struct Building
{
	int maxcapacity = capacity;
	int capacity = 5;
	int working = 0;
	//std::vector<std::shared_ptr<Villager>> workers;
	BuildingType type;
	int x;
	int y;

	Building(Map& map, int _x, int _y, BuildingType _type, TileType tile, int capacity_)
	{
		maxcapacity = capacity_;
		capacity = maxcapacity;
		x = _x;
		y = _y;
		map.add_structure_to_map(x, y, tile);
		type = _type;
	}
	void add_worker(int num)
	{
		working+=num;
	}
	int produce()
	{
		return working;
	}
	std::string ToString()
	{
		switch (type) {
		case Mill:
			return "Mill";
		case Farm:
			return "Farm";
		case Destroy:
			return "Destroy";
		case Select:
			return "Select";
		case Mine:
			return "Mine";
		case LumberjackBuilding:
			return "LumberjackBuilding";
		default:
			return "Unknown";
		}


	}
};

class Structures_Manager {
private:
	Map& map;
	Villager_work& work;
	Resources& resources;

	int selectedBuilding;

	bool selected = false;

	//int aviableJobs = 0;
	int adding_structure = false;
	int locx;
	int locy;

	std::vector < Building> buildings;

	int currentcapacity;
	TileType currentTile;
	Job currentJob;
	BuildingType currentType;
private:
	void find_and_delete_building(int x, int y) 
	{
		for (auto it = buildings.begin();it != buildings.end();++it)
		{
			if (it->x == x && it->y == y)
			{
				for (int i = 0;i < it->working;++i)
				{
					work.add_villager();
				}
				map.destroy_structure_on_map(x, y);
				buildings.erase(it);
				selected = false;
				selectedBuilding = -1;
				return;
			}
		}
	}
	void find_and_modify_building(int x, int y) 
	{
		for (auto it = buildings.begin();it != buildings.end();++it)
		{
			if (it->x == x && it->y == y)
			{
				//selectedBuilding = &(*it);
				selected = true;
				selectedBuilding = std::distance(buildings.begin(), it);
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
	Structures_Manager(Map& map_ref, Villager_work& work_ref, Resources& resources_ref)
		: map(map_ref), work(work_ref), resources(resources_ref) {	}

	size_t get_number_of_working_villagers()
	{
		size_t num=0;
		for (auto it = buildings.begin();it != buildings.end();++it)
		{
			num += it->working;
		}
		return num;
	}
	size_t kill_villagers(size_t num)
	{
		size_t killed = 0;
		size_t buildingIndex = 0;
		for (size_t i = 0; i< num; ++i)
		{
			if (buildings[buildingIndex].working > 0)
			{
				killed++;
				buildings[buildingIndex].add_worker(-1);
			}
			if (buildings[buildingIndex].working <= 0)
			{
				buildingIndex++;
			}
		}
		return num - killed;
	}
	auto get_selected_building() { return buildings[selectedBuilding]; }
	void change_capacity_of_workers_in_selected_building(int change)
	{
		int newcapacity = buildings[selectedBuilding].capacity+change;
		if (newcapacity >= 0 && newcapacity <= buildings[selectedBuilding].maxcapacity)
		{
			if (newcapacity < buildings[selectedBuilding].working)
			{
					work.add_villager();
					buildings[selectedBuilding].working--;
			}
			else 
			{
				add_check_if_villagers_can_work(buildings.begin()+selectedBuilding, currentJob, newcapacity - buildings[selectedBuilding].working, buildings[selectedBuilding].x, buildings[selectedBuilding].y);
			}
			buildings[selectedBuilding].capacity = newcapacity;
		}
	}
	bool was_building_selected() { return selected; }
	void make_buildings_produce_resources(Season season)
	{
		for (auto it = buildings.begin();it != buildings.end();++it)
		{
			if (it->type == Mill)
			{
				resources.make_bread(4*it->produce());
			}
			else if (it->type == LumberjackBuilding)
			{
				resources.add_wood(it->produce());
			}
			else if (it->type == Mine)
			{
				resources.add_stone(it->produce());
			}
			else if (it->type == Farm)
			{
				if (season != Winter)
				{
					resources.add_wheat(4*it->produce());
				}
				
			}
		}
	}
	bool is_adding_structure() { return adding_structure; }
	void stop_adding_structure()//Todo mozna neco chybi
	{
		adding_structure = false;
		map.rewrite_RemoveChar(locx, locy);
	}
	bool check_if_we_can_afford_building(BuildingType type)
	{
		if (type == Mill)
		{
			if (resources.get_stone() >= MillPrice)
			{
				resources.add_stone(-MillPrice);
				return true;
			}
			return false;
		}
		else if (type == Farm)
		{
			if (resources.get_wood() >= FarmPrice)
			{
				resources.add_wood(-FarmPrice);
				return true;
			}
			return false;
		}
		else if (type == LumberjackBuilding)
		{
			if (resources.get_stone() >= LumberjackPrice)
			{
				resources.add_stone(-LumberjackPrice);
				return true;
			}
			return false;
		}
		else if (type == Mine)
		{
			if (resources.get_wood() >= MinePrice)
			{
				resources.add_wood(-MinePrice);
				return true;
			}
			return false;
		}
	}
	bool tile_is_suitable_type_for_building(int x, int y)
	{
		auto gamemap = map.get_VisualStructures_map();
		if (currentType == Farm)
		{
			TileType tile = gamemap[x][y];
			if (tile == Grass)
			{
				return true;
			}
			else {
				return false;
			}
		}
		else if (currentType == Mine)
		{
			if (gamemap[x][y] == Rocks)
			{
				return true;
			}
			else {
				return false;
			}
		}
		else if (currentType == LumberjackBuilding)
		{
			if (gamemap[x][y] == Tree)
			{
				return true;
			}
			else {
				return false;
			}
		}
		return true;
	}
	void try_adding_structure( TileType symbol,Job job, BuildingType type, int capacity)
	{
		if (!adding_structure)
		{
			//selectedBuilding = null;
			if (type != Select)
			{
				currentJob = job;
			}
			currentType=type;
			currentTile = symbol;
			adding_structure = true;
			currentcapacity = capacity;
			//locx = generate_random_number_in_interval(0, gameHeight - 1);
			//locy = generate_random_number_in_interval(0, gameWidth - 1);
			locx = gameHeight / 2;
			locy = gameWidth / 2;
			map.add_planned_structure_to_map(locx,locy,currentTile); //predelat aby to bralo podle tlacitka
		}
		else
		{
			if (currentType == Destroy)
			{
				find_and_delete_building(locx, locy);
				map.rewrite_RemoveChar(locx, locy);
				adding_structure = false;
			}
			else if (currentType == Select)
			{
				find_and_modify_building(locx,locy);
				map.rewrite_RemoveChar(locx, locy);
				adding_structure = false;
			}
			else 
			{
				if (!find_if_there_is_building(locx, locy) && tile_is_suitable_type_for_building(locx,locy))
				{
					Building building(map, locx, locy, currentType, currentTile,currentcapacity);
	
					buildings.push_back(building);
					auto it = buildings.end() - 1;
				    add_check_if_villagers_can_work(it,currentJob, building.capacity-building.working, locx, locy);
					map.add_structure_to_map(locx, locy, currentTile);
					adding_structure = false;
				}
			}
		}
	}
	void check_if_buildings_needs_workers()
	{
		BuildingType type;
		for (auto it = buildings.begin();it != buildings.end();++it)
		{
			if (it->working < it->capacity)
			{
				type = it->type;
				auto aviablejobs = it->capacity - it->working;
				add_check_if_villagers_can_work(it, currentJob, aviablejobs, it->x, it->y);
			}
		}
	}
	
	void move_planned_structure( int add1,int add2)
	{
		if (adding_structure)
		{
			int newlocx = locx + add1;
			int newlocy = locy + add2;
			if (newlocx >= 0 && newlocx < gameHeight && newlocy < gameWidth && newlocy >= 0)
			{
				map.rewrite_RemoveChar(locx, locy);
				map.rewrite_AddChar(newlocx, newlocy, currentTile);
				locx = newlocx;
				locy = newlocy;
			}
		}
	}

	int add_check_if_villagers_can_work(std::vector<Building>::iterator it,Job& newjob, int aviableJobs, int workx, int worky)
	{
		//std::cout << "hleda se prace" << aviableJobs<<std::endl;
		int givenjobs = 0;
		std::vector<Villager> villagers = work.get_villagers();
		for (int i = 0;i < villagers.size(); ++i)
		{
			if (!villagers[i].check_if_job_checks_out(newjob) && givenjobs < aviableJobs && villagers[i].get_action()==Idle)
			{
				givenjobs++;
				villagers[i].give_job(newjob);
				Action find = FindWorkplace;
				villagers[i].change_Action(find);
				villagers[i].set_work_location(workx, worky);
				it->working++;
			}
			else if (givenjobs >= aviableJobs)
			{
				break;
			}
		}
		work.set_villagers(villagers);
		return givenjobs;
	}
	/*std::vector<Building>::iterator find_if_there_is_building_return_iterator(int x, int y)
	{
		for (auto it = buildings.begin();it != buildings.end();++it)
		{
			if (it->x == x && it->y == y)
			{
				return it;
			}
		}
		return buildings.end();
	}
	void assign_new_workers_to_buildings(std::vector<Villager> newWorkers)
	{
		for (auto it = newWorkers.begin(); it != newWorkers.end(); ++it)
		{
			std::tuple<int,int> workersLocation = it->get_loc();
			auto buildingIterator = find_if_there_is_building_return_iterator(std::get<0>(workersLocation), std::get<1>(workersLocation));
			if (buildingIterator != buildings.end())
			{
				buildingIterator->working++;
			}
		}
	}*/
};
#endif