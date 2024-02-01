#include <iostream>
#include <cstdlib>
#include <ctime>
#include <cstdlib>
#include <thread>
#include <chrono>
#include "map_generator.h"
#include <Windows.h>
#include "constants.h";
#include "villagers.h";
#include <conio.h>


void clearScreen() {
#ifdef _WIN32
    std::system("cls");
#else
    std::system("clear");
#endif
}




int main()
{
    Map map;
    Villager_work work;
    map.generateMap();
    while (true) {

        LockWindowUpdate(GetConsoleWindow());

        clearScreen();



        if (_kbhit()) {
            char key = _getch();
            if (key == 'R' || key == 'r') {
                work.add_villager(map);
            }
            else if (key == 'X' || key == 'x')
            {
                work.villagers_action(map);
            }
        }




        map.printMap();

        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        LockWindowUpdate(NULL);

    }
}

