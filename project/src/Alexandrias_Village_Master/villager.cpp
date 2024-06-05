#include "villagers.h"



inline int generate_random_number_in_interval(int min, int max)
{
	std::random_device rd;
	std::mt19937 mt(rd());
	std::uniform_int_distribution<int> dist(min, max);
	return dist(mt);
}

Villager_work::Villager_work(Map& map_, Resources& resources_) :map(map_), resources(resources_) {}
void Villager_work::villagers_action()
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

bool Villager_work::Are_Villagers_FindingWorkPlace()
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
void Villager_work::add_villager()
{
	villagers.push_back(map);
}

std::vector<Villager> Villager_work::get_villagers()
{
	return villagers;
}

void Villager_work::set_villagers(std::vector<Villager> _villagers)
{
	villagers = _villagers;
}

int Villager_work::kill_villagers(int num)
{
	int killed = 0;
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
		map.rewrite_RemoveTile(std::get<0>(loc), std::get<1>(loc));
		villagers.erase(it2);
	}
	return num - killed;
}
int Villager_work::get_number_of_Idle_villagers()
{
	int num = 0;
	for (auto it = villagers.begin(); it != villagers.end(); ++it)
	{
		if (it->get_action() == Idle)
		{
			num++;
		}
	}
	return num;
}

Villager::Villager(Map& map) :workx(-1), worky(-1) {
	// Generate random x and y coordinates
	int randomX = generate_random_number_in_interval(0, gameHeight - 1);
	int randomY = generate_random_number_in_interval(0, gameWidth - 1);
	locx = randomX;
	locy = randomY;
	map.rewrite_AddTile(randomX, randomY, VillagerTile);

}
void Villager::take_action(Map& map, Resources& resources)
{
	if (action == Idle) //makes the villiger walk into a random direction
	{
		int newlocx, newlocy;
		int xy = generate_random_number_in_interval(0, 1);
		if (xy == 0)
		{
			int add = generate_random_number_in_interval(-1, 1);
			newlocx = locx + add;
			newlocy = locy;
			if (newlocx >= 0 && (newlocx) < gameHeight)
			{
				map.rewrite_RemoveTile(locx, locy);
				map.rewrite_AddTile(newlocx, newlocy, VillagerTile);

				locx = newlocx;
				locy = newlocy;
			}
		}
		else
		{
			int add = generate_random_number_in_interval(-1, 1);
			newlocx = locx;
			newlocy = locy + add;
			if (newlocy >= 0 && newlocy < gameWidth)
			{
				map.rewrite_RemoveTile(locx, locy);
				map.rewrite_AddTile(newlocx, newlocy, VillagerTile);

				locx = newlocx;
				locy = newlocy;
			}
		}
	}
	else if (action == FindWorkplace) //makes the villiger walk to the workplace in a line 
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
			map.rewrite_RemoveTile(locx, locy);
			map.rewrite_AddTile(newlocx, newlocy, VillagerTile);
		}
		if (newlocx == workx && newlocy == worky)
		{
			map.rewrite_RemoveTile(locx, locy);
			action = Work;
		}
		locx = newlocx;
		locy = newlocy;

	}
}
void Villager::give_job(Job& newjob)
{
	job = newjob;
}
void Villager::change_Action(Action& newaction)
{
	action = newaction;
}
const bool Villager::check_if_job_checks_out(Job& job2)
{
	if (job == job2)
	{
		return true;
	}
	return false;
}
void Villager::set_work_location(int x, int y)
{
	workx = x;
	worky = y;
}
const Action Villager::get_action()
{
	return action;
}
std::tuple<int, int> Villager::get_loc() {
	return std::make_pair(locx, locy);
}