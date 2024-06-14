#ifndef GAMECORE
#define GAMECORE

#include <iostream>
#include <ctime>
#include <cstdlib>
#include <thread>
#include <chrono>
#include "map_generator.h"
#include "constants.h"
#include "villagers.h"
#include <chrono>
#include <time.h>
#include <SFML/Graphics.hpp>
#include "screen_generator.h"
#include "structure_manager.h"
#include "resources.h"
#include <memory>

class AlexandriasVillageMaster {
private:
    Map map;
    Resources resources;
    Villager_work work;
    Structures_Manager structures;
    Screen screen;
    sf::RenderWindow& window;

    sf::View view;

    const std::chrono::seconds interval = std::chrono::seconds(1);
    bool paused = true;
    std::chrono::high_resolution_clock::time_point lastExecutionTime = std::chrono::high_resolution_clock::now();
    std::chrono::high_resolution_clock::time_point currentTime = std::chrono::high_resolution_clock::now();
    std::chrono::seconds elapsed = std::chrono::duration_cast<std::chrono::seconds>(currentTime - lastExecutionTime);
    sf::Clock clock;
    sf::Time cooldown = sf::milliseconds(50);
    GameState state = None;

    Season currentSeason = Spring;
    int seasonIndex = 0;
    int seasonTimer = 0;

    BuildingType buildingBeingBuilt = NoBuilding;
    ResourceTypes spentResource = NoResource;
    int amoutSpent = 0;

private:
    void move_season();
    void make_round_tick(); //makes everithing produce resources and check hunger
    void Hunger(); //checks if any villagers have to die
    void Building_Button_Press(Job job, BuildingType type, TileType Tile, Structures_Manager& structures, int capacity);

public:
    AlexandriasVillageMaster(float tileSize, sf::RenderWindow& window_, sf::View& view_);

    void run_game(); //game loop
};

#endif
