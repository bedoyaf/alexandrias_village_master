#include "Alexandrias_Village_Master.h"
#include <iostream>
#include <ctime>
#include <cstdlib>
#include <thread>
#include <chrono>
#include "map_generator.h"
#include "constants.h";
#include "villagers.h";
#include <conio.h>
#include <chrono>
#include <time.h>
#include <SFML/Graphics.hpp>
#include "screen_generator.h"
#include "structure_manager.h";
#include "Resources.h"
#include <memory>

void clearScreen() {
#ifdef _WIN32
    std::system("cls");
#else
    std::system("clear");
#endif
}

void make_round_tick(Villager_work& work, Structures_Manager& structures,Map& map, Resources& resources)
{
    work.villagers_action(map,resources);
    structures.make_buildings_produce_resources(resources);
}


int main()
{
    const sf::Time frameTime = sf::seconds(1.0f / 60.0f);
    sf::RenderWindow window(sf::VideoMode(800, 400), "Alexandrias Village Master");

    int tileSize = std::min(window.getSize().x / (screenWidth), window.getSize().y / (screenHeight));
    sf::Vector2u windowSize = window.getSize();
    sf::View view;
    view.setSize(sf::Vector2f(windowSize.x, windowSize.y));
    view.setCenter(sf::Vector2f(windowSize.x/2, windowSize.y/2));
    window.setView(view);



    //resources
  //  int food = 0;

    //Seagram tfb.ttf


    Map map;
    Screen screen(tileSize);
    Villager_work work;
    Structures_Manager structures;
    Resources resources;
    map.generateMap();

    bool paused = true;

    const auto interval = std::chrono::seconds(3);

    auto lastExecutionTime = std::chrono::high_resolution_clock::now();
    auto currentTime = std::chrono::high_resolution_clock::now();
    auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(currentTime - lastExecutionTime);

    sf::Clock clock;
    sf::Time cooldown = sf::milliseconds(50);


    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }
            // Check key press with a cooldown
            if (event.type == sf::Event::KeyPressed && clock.getElapsedTime() >= cooldown) {
                // Your action here
                if (event.key.code == sf::Keyboard::R) {
                    //make_round_tick(work, structures, map, resources);
                    work.add_villager(map);
                    structures.check_if_buildings_needs_workers(work);
                }
                else if (event.key.code == sf::Keyboard::X)
                {
                    //work.villagers_action(map,resources);
                    make_round_tick(work, structures, map, resources);
                }
                else if (event.key.code == sf::Keyboard::Space && clock.getElapsedTime() >= cooldown)
                {
                    paused = !paused;
                }
                else if (event.key.code == sf::Keyboard::M )
                {
                    Job baker = Baker;
                    //work.add_check_if_villagers_can_work(baker,);
                    BuildingType mill = Mill;
                    structures.try_adding_structure(map,millTile,baker,work, mill);
                }
                else if (event.key.code == sf::Keyboard::D)
                {
                    Job baker = Unemployed;
                    //work.add_check_if_villagers_can_work(baker,);
                    BuildingType mill = Destroy;
                    structures.try_adding_structure(map, destroyTile, baker, work, mill);
                }
                else if (event.key.code == sf::Keyboard::Left) {
                    structures.move_planned_structure(map, 0, -1);
                }
                else if (event.key.code == sf::Keyboard::Right) {
                    structures.move_planned_structure(map,0,1);
                }
                else if (event.key.code == sf::Keyboard::Up) {
                    structures.move_planned_structure(map, -1, 0);
                }
                else if (event.key.code == sf::Keyboard::Down) {
                    structures.move_planned_structure(map, 1, 0);
                }
                // Reset the cooldown timer
                clock.restart();
            }
        }

        if (!paused)
        {
            currentTime = std::chrono::high_resolution_clock::now();
            elapsed = std::chrono::duration_cast<std::chrono::seconds>(currentTime - lastExecutionTime);
        }

        
        if (elapsed >= interval) {
            work.villagers_action(map,resources);
            lastExecutionTime = currentTime;
        }

        window.clear();

        // Draw your game objects here using SFML primitives or textures
        // For example, draw the map
        screen.print_screen(map,window,view,resources);

        window.display();





       /* Villager vil(map);

        std::shared_ptr<Villager> v = std::make_shared<Villager>(vil);
        Action idle = FindWorkplace;
        v->change_Action(idle);
        v->sadam = 1;*/

    }
}
