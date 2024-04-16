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

void make_round_tick(Villager_work& work, Structures_Manager& structures, Map& map, Resources& resources)
{
	work.villagers_action();
	structures.make_buildings_produce_resources();
}


void Building_Button_Press(Job job, BuildingType type, TileType Tile, Structures_Manager& structures, int capacity)
{
	structures.try_adding_structure( Tile, job, type, capacity);
}



int main()
{
	const sf::Time frameTime = sf::seconds(1.0f / 60.0f);
	sf::RenderWindow window(sf::VideoMode(800, 400), "Alexandrias Village Master");

	int tileSize = std::min(window.getSize().x / (screenWidth), window.getSize().y / (screenHeight));
	sf::Vector2u windowSize = window.getSize();
	sf::View view;
	view.setSize(sf::Vector2f(windowSize.x, windowSize.y));
	view.setCenter(sf::Vector2f(windowSize.x / 2, windowSize.y / 2));
	window.setView(view);


	Map map;
	Resources resources;
	Villager_work work(map, resources);
	Structures_Manager structures(map, work, resources);
	Screen screen(tileSize, map, resources, structures);
	map.generateMap();

	bool paused = true;

	const auto interval = std::chrono::seconds(3);

	auto lastExecutionTime = std::chrono::high_resolution_clock::now();
	auto currentTime = std::chrono::high_resolution_clock::now();
	auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(currentTime - lastExecutionTime);

	sf::Clock clock;
	sf::Time cooldown = sf::milliseconds(50);
	GameState state = None;

	while (window.isOpen()) {
		sf::Event event;
		while (window.pollEvent(event)) {
			if (event.type == sf::Event::Closed) {
				window.close();
			}
			// Check key press with a cooldown
			if (event.type == sf::Event::KeyPressed && clock.getElapsedTime() >= cooldown) {
				// Your action here
				if (state == None)
				{
					if (event.key.code == sf::Keyboard::R) {
						//make_round_tick(work, structures, map, resources);
						work.add_villager();
						structures.check_if_buildings_needs_workers();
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
					else if (event.key.code == sf::Keyboard::M)
					{
						state = Placing;
						Building_Button_Press(Miller, Mill, MillTile, structures,5);
					}
					else if (event.key.code == sf::Keyboard::F)
					{
						state = Placing;
						Building_Button_Press(Farmer, Farm, FarmTile, structures, 2);
					}
					else if (event.key.code == sf::Keyboard::U)
					{
						state = Placing;
						Building_Button_Press(Miner, Mine, MineTile, structures, 10);
					}
					else if (event.key.code == sf::Keyboard::D)
					{
						state = Placing;
						Building_Button_Press(Unemployed, Destroy, DestroyTile, structures, 0);
					}
					else if (event.key.code == sf::Keyboard::Z)
					{
						state = Placing;
						Building_Button_Press(Unemployed, Select, DestroyTile, structures,0);
					}
				}
				else if (state == Placing)
				{
					if (event.key.code == sf::Keyboard::Left) {
						structures.move_planned_structure( 0, -1);
					}
					else if (event.key.code == sf::Keyboard::Right) {
						structures.move_planned_structure( 0, 1);
					}
					else if (event.key.code == sf::Keyboard::Up) {
						structures.move_planned_structure( -1, 0);
					}
					else if (event.key.code == sf::Keyboard::Down) {
						structures.move_planned_structure( 1, 0);
					}
					else if (event.key.code == sf::Keyboard::M)
					{
						Building_Button_Press(Miller, Mill, MillTile, structures,5);
					}
					else if (event.key.code == sf::Keyboard::F)
					{
						Building_Button_Press(Farmer, Farm, FarmTile, structures, 2);
					}
					else if (event.key.code == sf::Keyboard::U)
					{
						Building_Button_Press(Miner, Mine, MineTile, structures, 10);
					}
					else if (event.key.code == sf::Keyboard::D)
					{
						Building_Button_Press(Unemployed, Destroy,  DestroyTile, structures,0);
					}
					else if (event.key.code == sf::Keyboard::Z)
					{
						Building_Button_Press(Unemployed, Select, DestroyTile, structures,0);
					}
					else if (event.key.code == sf::Keyboard::Escape) {
						structures.stop_adding_structure();
					}
					if (!structures.is_adding_structure())
					{
						state = None;
					}
				}
				if (structures.was_building_selected())
				{
					if (event.key.code == sf::Keyboard::Add) 
					{
						structures.change_capacity_of_workers_in_selected_building(1);
					}
					else if (event.key.code == sf::Keyboard::Subtract) 
					{
						structures.change_capacity_of_workers_in_selected_building(-1);
					}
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
			work.villagers_action();
			lastExecutionTime = currentTime;
		}

		window.clear();

		// Draw your game objects here using SFML primitives or textures
		// For example, draw the map
		screen.print_screen( window, view);

		window.display();



	}
}
