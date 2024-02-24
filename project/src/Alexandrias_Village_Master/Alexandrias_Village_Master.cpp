#include "Alexandrias_Village_Master.h"
#include <iostream>
#include <ctime>
#include <cstdlib>
#include <thread>
#include <chrono>
#include "map_generator.h"
//#include <Windows.h>
#include "constants.h";
#include "villagers.h";
#include <conio.h>
#include <chrono>
#include <time.h>
#include <SFML/Graphics.hpp>

void clearScreen() {
#ifdef _WIN32
    std::system("cls");
#else
    std::system("clear");
#endif
}




int main()
{
   /* Map map;
    Villager_work work;
    map.generateMap();

    bool paused = true;

    const auto interval = std::chrono::seconds(3);


    auto lastExecutionTime = std::chrono::high_resolution_clock::now();
    auto currentTime = std::chrono::high_resolution_clock::now();
    auto elapsed = duration_cast<std::chrono::seconds>(currentTime - lastExecutionTime);
    while (true) {

        LockWindowUpdate(GetConsoleWindow());

        clearScreen();


        if (!paused)
        {
            currentTime = std::chrono::high_resolution_clock::now();
            elapsed = duration_cast<std::chrono::seconds>(currentTime - lastExecutionTime);
        }
        
        if (_kbhit()) {
            char key = _getch();
            if (key == 'R' || key == 'r') {
                work.add_villager(map);
            }
            else if (key == 'X' || key == 'x')
            {
                work.villagers_action(map);
            }
            else if (key == ' ')
            {
                if (paused){paused = false;}
                else { paused = true; }
            }
        }
        if (elapsed >= interval) {
            work.villagers_action(map);
            lastExecutionTime = currentTime;
        }

        map.printMap();

        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        LockWindowUpdate(NULL);

    }*/
    sf::RenderWindow window(sf::VideoMode(800, 600), "Alexandrias Village Master");

    Map map;
    Villager_work work;
    map.generateMap();

    bool paused = true;

    const auto interval = std::chrono::seconds(3);

    auto lastExecutionTime = std::chrono::high_resolution_clock::now();
    auto currentTime = std::chrono::high_resolution_clock::now();
    auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(currentTime - lastExecutionTime);

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }
        }

        if (!paused)
        {
            currentTime = std::chrono::high_resolution_clock::now();
            elapsed = std::chrono::duration_cast<std::chrono::seconds>(currentTime - lastExecutionTime);
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::R)) {
            work.add_villager(map);
        }
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::X))
        {
            work.villagers_action(map);
        }
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space))
        {
            paused = !paused;
        }

        if (elapsed >= interval) {
            work.villagers_action(map);
            lastExecutionTime = currentTime;
        }

        window.clear();

        // Draw your game objects here using SFML primitives or textures
        // For example, draw the map
        map.printMap();

        window.display();

        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}
