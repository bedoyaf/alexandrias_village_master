#include <iostream>
#include <vector>
#include <sstream>
#include <random>
#include "map_generator.h"
#include "constants.h";
#include "Resources.h"

#ifndef Villagers
#define Villagers



/*
ok pointry nebudou fungovat
chce to udelat vesnicany existujici jenom kdyz nemaji praci
resources jdou z budov


*/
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
protected:
	//std::tuple <int, int> location;
	int locx, locy;
	Action action = Idle;
	int workx, worky;
	Job job = Unemployed;
public:
	Villager(Map& map) {
		// Generate random x and y coordinates
			int randomX = generate_random_number_in_interval(0, gameHeight-1);  // Adjust the interval as needed
			int randomY = generate_random_number_in_interval(0, gameWidth-1);  // Adjust the interval as needed

			// Set the random location
			//location = std::make_tuple(randomX, randomY);
			locx = randomX;
			locy = randomY;
			map.rewrite_AddChar(randomX, randomY, villagerChar);

	}
	void take_action(Map& map,Resources& resources)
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
						map.rewrite_AddChar(newlocx, newlocy, villagerChar);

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
						map.rewrite_AddChar(newlocx, newlocy, villagerChar);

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
			else if(locy==worky && locx == workx)
			{
				action = Work;
			}
			if (newlocx != workx || newlocy != worky)
			{
				map.rewrite_RemoveChar(locx, locy);
				map.rewrite_AddChar(newlocx, newlocy, villagerChar);
			}
			if (newlocx == workx && newlocy == worky)
			{
				map.rewrite_RemoveChar(locx, locy);
				
			}
			locx = newlocx;
			locy = newlocy;
			
		}
		else if (action == Work)
		{
			if (job == Baker)
			{
				resources.add_food(1);
			}
		}
	}
	void give_job(Job& newjob)
	{
		job = newjob;
	}
	void change_Action(Action& newaction)
	{
		action=newaction;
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
};

class Villager_work
{
private:
	std::vector<Villager> villagers;
public:
	void villagers_action(Map& map,Resources& resources)
	{
		std::vector<std::vector<Villager>::iterator> iterators_to_erase;
		for (auto it=villagers.begin();it!=villagers.end();++it)
		{
			it->take_action(map,resources);
			if (it->get_action() == Work)
			{
				iterators_to_erase.push_back(it);
			}
		}
		for (auto it = iterators_to_erase.begin(); it != iterators_to_erase.end(); ++it) {
			villagers.erase(*it);
		}
	}
	void add_villager(Map& map)
	{
		villagers.push_back(map);
	}
	/*int add_check_if_villagers_can_work(Job& newjob, int aviableJobs, int workx, int worky)
	{
		//std::cout << "hleda se prace" << aviableJobs<<std::endl;
		int givenjobs = 0;
		for (int i = 0;i < villagers.size(); ++i)
		{
			if (!villagers[i].check_if_job_checks_out(newjob) && givenjobs<aviableJobs )
			{
				givenjobs++;
				villagers[i].give_job(newjob);
				Action find = FindWorkplace;
				villagers[i].change_Action(find);
				villagers[i].set_work_location(workx, worky);
				//std::cout << "nasel praci" << std::endl;
			}
			else if(givenjobs>=aviableJobs)
			{
				break;
			}
		}
		return givenjobs;
	}*/
	std::vector<Villager> get_villagers()
	{
		return villagers;
	}
	void set_villagers(std::vector<Villager> _villagers)
	{
		villagers = _villagers;
	}
};


#endif