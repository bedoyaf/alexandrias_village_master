#pragma once
#include <iostream>
#include <vector>
#include <sstream>
#include "constants.h";
#include <SFML/Graphics.hpp>
#include <algorithm>
#include "map_generator.h"
#include "Resources.h"
#include "structure_manager.h"

#ifndef screenGenerator
#define screenGenerator
class Screen 
{
private:
	Resources& resources;
	Map& mapManager;
	Structures_Manager& structures;

	int tileSize;
	sf::Texture VillagerTexture;
	sf::Texture GrassTexture;
	sf::Texture StoneTexture;
	sf::Texture TreeTexture;
	sf::Texture ControlsMenuTexture;
	sf::Texture ResourcesMenuTexture;
	sf::Texture MineTexture;
	sf::Texture FarmTexture;
	sf::Texture MillTexture;
	sf::Texture DestroyTexture;
	sf::Text FoodText;
	sf::Text WoodText;
	sf::Text StoneText;
	sf::Font font;
	sf::Text SelectedBuilding;
	sf::Text SelectedBuilding_number_of_workers;

public:
	Screen(int _tilesize, Map& map_, Resources& resources_, Structures_Manager& structures_):tileSize(_tilesize), mapManager(map_), resources(resources_), structures(structures_)
	{
		//textures
		if (!VillagerTexture.loadFromFile("textures/villager.png")) {
		}
		if (!GrassTexture.loadFromFile("textures/Grass.png")) {
		}
		if (!StoneTexture.loadFromFile("textures/Stone.png")) {
		}
		if (!TreeTexture.loadFromFile("textures/Tree.png")) {
		}
		if (!ControlsMenuTexture.loadFromFile("textures/Controls.png")) {
		}
		if (!ResourcesMenuTexture.loadFromFile("textures/Resources.png")) {
		}
		if (!MillTexture.loadFromFile("textures/Mill.png")) {
		}
		if (!DestroyTexture.loadFromFile("textures/Destroy.png")) {
		}
		if (!FarmTexture.loadFromFile("textures/Field.png")) {
		}
		if (!MineTexture.loadFromFile("textures/Mine.png")) {
		}

		//text
		FoodText.setCharacterSize(24);
		FoodText.setFillColor(sf::Color::Red); 
		FoodText.setPosition(screenWidth*tileSize*0.05, screenHeight*tileSize*0.85); 
		//FoodText.setPosition(20, 20);
		if (!font.loadFromFile("textures/Seagram tfb.ttf")) {
			// Handle loading error
		}
		FoodText.setFont(font);
		FoodText.setString("Food: " + std::to_string(0));


		//text
		SelectedBuilding.setCharacterSize(24);
		SelectedBuilding.setFillColor(sf::Color::Red);
		SelectedBuilding.setPosition(screenWidth * tileSize * 0.93, screenHeight * tileSize * 0.05);
		if (!font.loadFromFile("textures/Seagram tfb.ttf")) {
			// Handle loading error
		}
		SelectedBuilding.setFont(font);
		SelectedBuilding.setString("B: None");

		//text
		SelectedBuilding_number_of_workers.setCharacterSize(22);
		SelectedBuilding_number_of_workers.setFillColor(sf::Color::Red);
		SelectedBuilding_number_of_workers.setPosition(screenWidth * tileSize * 0.95, screenHeight * tileSize * 0.12);

		SelectedBuilding_number_of_workers.setFont(font);
		SelectedBuilding_number_of_workers.setString("0/0");

	}
	void print_screen(sf::RenderWindow& window, sf::View& view)
	{
		const int aspectRatio = 1;
		std::vector<std::vector<TileType>> map = mapManager.get_Visual_map();
		const int maxTileSize = 50; // Adjust this value as needed
		view.setSize(window.getSize().x, window.getSize().y);
		tileSize = std::min(tileSize, maxTileSize);
		sf::Vector2f centerPoint(window.getSize().x / 2, window.getSize().y / 2);
		view.setCenter(centerPoint);

		for (int i = 0; i < gameHeight; ++i) {                     //game map
			for (int j = 0; j < gameWidth; ++j) {
				sf::Sprite sprite;
				sprite.setPosition(j * tileSize, i * tileSize);
				if (map[i][j] == Grass) {
					sprite.setTexture(GrassTexture);
				}
				if (map[i][j] == Tree) {
					sprite.setTexture(TreeTexture);
				}
				if (map[i][j] == Stone) {
					sprite.setTexture(StoneTexture);
				}
				else if (map[i][j] == VillagerTile) {
					sprite.setTexture(VillagerTexture);
				}
				else if (map[i][j] == MillTile) {
					sprite.setTexture(MillTexture);
				}
				else if (map[i][j] == MineTile) {
					sprite.setTexture(MineTexture);
				}
				else if (map[i][j] == FarmTile) {
					sprite.setTexture(FarmTexture);
				}
				else if (map[i][j] == DestroyTile) {
					sprite.setTexture(DestroyTexture);
				}
				sprite.setPosition(j * tileSize, i * tileSize);
				sprite.setScale(tileSize / static_cast<float>(VillagerTexture.getSize().x), tileSize / static_cast<float>(VillagerTexture.getSize().y));
				window.draw(sprite);
			}
		}
		for (int i = 0; i < screenHeight; ++i) {                     //Controls Menu
			for (int j = gameWidth; j < screenWidth+5; ++j) {
				sf::Sprite sprite;
				sprite.setPosition(j * tileSize, i * tileSize);
			    sprite.setTexture(ControlsMenuTexture);
				sprite.setPosition(j * tileSize, i * tileSize);
				sprite.setScale(tileSize / static_cast<float>(ResourcesMenuTexture.getSize().x), tileSize / static_cast<float>(ResourcesMenuTexture.getSize().y));
				window.draw(sprite);
			}
		}
		for (int i = gameHeight; i < screenHeight; ++i) {                     //Resources Menu
			for (int j = 0; j < screenWidth+6; ++j) {
				sf::Sprite sprite;
				sprite.setPosition(j * tileSize, i * tileSize);
			    sprite.setTexture(ResourcesMenuTexture);
				sprite.setPosition(j * tileSize, i * tileSize);
				sprite.setScale(tileSize / static_cast<float>(ResourcesMenuTexture.getSize().x), tileSize / static_cast<float>(ResourcesMenuTexture.getSize().y));
				window.draw(sprite);
			}
		}
		//resources
		FoodText.setString("Food: " + std::to_string(resources.get_food()));
	//	FoodText.setPosition(screenWidth * tileSize * 0.05, screenHeight * tileSize * 0.85);
		//FoodText.setFont(font);
		// 
		//building info
		if (structures.was_building_selected())
		{
			auto building = structures.get_selected_building();
			SelectedBuilding.setString("B: "+building.ToString());
			SelectedBuilding_number_of_workers.setString(std::to_string(building.working)+" / "+std::to_string(building.capacity));
		}
		else {
			SelectedBuilding.setString("B: None");
			SelectedBuilding_number_of_workers.setString("0 / 0");
		}
	//	SelectedBuilding.setPosition(screenWidth * tileSize * 0.05, screenHeight * tileSize * 0.85);
		//SelectedBuilding.setFont(font);
	 	window.draw(FoodText);
		window.draw(SelectedBuilding);
		window.draw(SelectedBuilding_number_of_workers);
	}
};
#endif