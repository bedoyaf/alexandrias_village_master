#ifndef VILLAGERS_H
#define VILLAGERS_H

#include <iostream>
#include <vector>
#include <sstream>
#include <random>
#include "map_generator.h"
#include "constants.h"
#include "Resources.h"


inline int generate_random_number_in_interval(int min, int max);


class Villager {
protected:
    int locx, locy;
    Action action = Idle;
    int workx, worky;
    Job job = Unemployed;

public:
    Villager(Map& map);
    void take_action(Map& map, Resources& resources);
    void give_job(Job& newjob);
    void change_Action(Action& newaction);
    const bool check_if_job_checks_out(Job& job2);
    void set_work_location(int x, int y);
    const Action get_action();
    std::tuple<int, int> get_loc();
};

class Villager_work {
private:
    Map& map;
    Resources& resources;
    std::vector<Villager> villagers;
    std::vector<size_t> indexes_to_erase;

public:
    Villager_work(Map& map_, Resources& resources_);
    void villagers_action();
    bool Are_Villagers_FindingWorkPlace();
    void add_villager();
    std::vector<Villager> get_villagers();
    void set_villagers(std::vector<Villager> _villagers);
    int kill_villagers(int num);
    int get_number_of_Idle_villagers();
};

#endif
