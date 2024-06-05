

#pragma once

#ifndef STRUCTURES_H
#define STRUCTURES_H

#include <iostream>
#include <vector>
#include <sstream>
#include <random>
#include "map_generator.h"
#include "constants.h"
#include "villagers.h"
#include <tuple>


struct Building
{
    int maxcapacity = 5;
    int capacity = 5;
    int working = 0;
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
        working += num;
    }

    const int produce()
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

    int selectedBuilding = -1;
    std::vector<Building> buildings;

    int currentcapacity = -1;
    TileType currentTile;
    Job currentJob;
    BuildingType currentType;
    bool selected = false;
    int adding_structure = false;
    int locx = -1;
    int locy = -1;

private:
    void find_and_delete_building(int x, int y);
    void find_and_modify_building(int x, int y);
    bool find_if_there_is_building(int x, int y);
    int add_check_if_villagers_can_work(std::vector<Building>::iterator it, Job& newjob, int aviableJobs, int workx, int worky);

public:
    Structures_Manager(Map& map_ref, Villager_work& work_ref, Resources& resources_ref)
        : currentType(NoBuilding), currentTile(Empty), currentJob(Unemployed), selectedBuilding(NoBuilding)
        , map(map_ref), work(work_ref), resources(resources_ref) {}

    int get_number_of_working_villagers();
    int kill_villagers(int num);
    Building& get_selected_building();
    void change_capacity_of_workers_in_selected_building(int change);
    const bool was_building_selected();
    void make_buildings_produce_resources(Season season);
    const bool is_adding_structure();
    void stop_adding_structure();
    bool check_if_we_can_afford_building(BuildingType type);
    bool tile_is_suitable_type_for_building(int x, int y);
    void try_adding_structure(TileType symbol, Job job, BuildingType type, int capacity);
    void check_if_buildings_needs_workers();
    void move_planned_structure(int add1, int add2);
};

#endif
