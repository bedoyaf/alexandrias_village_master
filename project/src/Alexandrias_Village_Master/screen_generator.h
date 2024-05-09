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
#include <filesystem>
#include <filesystem>

#ifndef screenGenerator
#define screenGenerator
class Screen 
{
private:
	Resources& resources;
	Map& mapManager;
	Structures_Manager& structures;
	sf::RenderWindow& window;
	sf::View& view;


	int tileSize;
	sf::Texture VillagerTexture;
	sf::Texture GrassSpringTexture;
	sf::Texture GrassSummerTexture;
	sf::Texture GrassWinterTexture;
	sf::Texture GrassAutumnTexture;
	sf::Texture StoneTexture;
	sf::Texture TreeSpringTexture;
	sf::Texture TreeSummerTexture;
	sf::Texture TreeWinterTexture;
	sf::Texture TreeAutumnTexture;
	sf::Texture ControlsMenuTexture;
	sf::Texture ResourcesMenuTexture;
	sf::Texture MineTexture;
	sf::Texture FarmSpringTexture;
	sf::Texture FarmSummerTexture;
	sf::Texture FarmAutumnTexture;
	sf::Texture FarmWinterTexture;
	sf::Texture MillTexture;
	sf::Texture DestroyTexture;
	sf::Texture LumberjackTexture;
	sf::Text FoodText;
	sf::Text WoodText;
	sf::Text StoneText;
	sf::Text WheatText;
	sf::Font font;
	sf::Text SelectedBuilding;
	sf::Text SelectedBuilding_number_of_workers;

public:
	Screen(int _tilesize, Map& map_, Resources& resources_, Structures_Manager& structures_, sf::RenderWindow& window_, sf::View& view_): window(window_), view(view_), tileSize(_tilesize), mapManager(map_), resources(resources_), structures(structures_)
	{
		//textures
		if (!VillagerTexture.loadFromFile("textures/villager.png")) {
			std::filesystem::path currentPath = std::filesystem::current_path();
			std::cout << std::filesystem::current_path();
		}
		if (!GrassSpringTexture.loadFromFile("textures/GrassSpring.png")) {
		}
		if (!GrassSummerTexture.loadFromFile("textures/GrassSummer.png")) {
		}
		if (!GrassAutumnTexture.loadFromFile("textures/GrassAutumn.png")) {
		}
		if (!GrassWinterTexture.loadFromFile("textures/GrassWinter.png")) {
		}
		if (!StoneTexture.loadFromFile("textures/Stone.png")) {
		}
		if (!TreeSpringTexture.loadFromFile("textures/TreeSpring.png")) {
		}
		if (!TreeSummerTexture.loadFromFile("textures/TreeSummer.png")) {
		}
		if (!TreeAutumnTexture.loadFromFile("textures/TreeAutumn.png")) {
		}
		if (!TreeWinterTexture.loadFromFile("textures/TreeWinter.png")) {
		}
		if (!ControlsMenuTexture.loadFromFile("textures/Controls.png")) {
		}
		if (!ResourcesMenuTexture.loadFromFile("textures/Resources.png")) {
		}
		if (!MillTexture.loadFromFile("textures/Mill.png")) {
		}
		if (!DestroyTexture.loadFromFile("textures/Destroy.png")) {
		}
		if (!FarmSpringTexture.loadFromFile("textures/FieldSpring.png")) {
		}
		if (!FarmSummerTexture.loadFromFile("textures/FieldSummer.png")) {
		}
		if (!FarmWinterTexture.loadFromFile("textures/FieldWinter.png")) {
		}
		if (!FarmAutumnTexture.loadFromFile("textures/FieldAutumn.png")) {
		}
		if (!MineTexture.loadFromFile("textures/Mine.png")) {
		}
		if (!LumberjackTexture.loadFromFile("textures/WoodCutter.png")) {
		}

		//text
		WheatText.setCharacterSize(24);
		WheatText.setFillColor(sf::Color::Red); 
		WheatText.setPosition(screenWidth*tileSize*0.25, screenHeight*tileSize*0.85); 
		//FoodText.setPosition(20, 20);
		if (!font.loadFromFile("textures/Seagram tfb.ttf")) {
			// Handle loading error
		}
		WheatText.setFont(font);
		WheatText.setString("Wheat: " + std::to_string(0));
		//text
		StoneText.setCharacterSize(24);
		StoneText.setFillColor(sf::Color::Black);
		StoneText.setPosition(screenWidth * tileSize * 0.45, screenHeight * tileSize * 0.85);
		//FoodText.setPosition(20, 20);
		if (!font.loadFromFile("textures/Seagram tfb.ttf")) {
			// Handle loading error
		}
		StoneText.setFont(font);
		StoneText.setString("Stone: " + std::to_string(0));

		//text
		FoodText.setCharacterSize(24);
		FoodText.setFillColor(sf::Color::Red);
		FoodText.setPosition(screenWidth * tileSize * 0.05, screenHeight * tileSize * 0.85);
		//FoodText.setPosition(20, 20);
		if (!font.loadFromFile("textures/Seagram tfb.ttf")) {
			// Handle loading error
		}
		FoodText.setFont(font);
		FoodText.setString("Food: " + std::to_string(0));
		//text
		WoodText.setCharacterSize(24);
		WoodText.setFillColor(sf::Color::Green);
		WoodText.setPosition(screenWidth * tileSize * 0.65, screenHeight * tileSize * 0.85);
		//FoodText.setPosition(20, 20);
		if (!font.loadFromFile("textures/Seagram tfb.ttf")) {
			// Handle loading error
		}
		WoodText.setFont(font);
		WoodText.setString("Wood: " + std::to_string(0));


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
	void print_screen( Season season)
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
					if (season == Spring)
					{
						sprite.setTexture(GrassSpringTexture);
					}
					else if (season == Summer)
					{
						sprite.setTexture(GrassSummerTexture);
					}
					else if (season == Autumn)
					{
						sprite.setTexture(GrassAutumnTexture);
					}
					else if (season == Winter)
					{
						sprite.setTexture(GrassWinterTexture);
					}
				}
				else if (map[i][j] == Tree) {
					if (season == Spring)
					{
						sprite.setTexture(TreeSpringTexture);
					}
					else if (season == Summer)
					{
						sprite.setTexture(TreeSummerTexture);
					}
					else if (season == Autumn)
					{
						sprite.setTexture(TreeAutumnTexture);
					}
					else if (season == Winter)
					{
						sprite.setTexture(TreeWinterTexture);
					}
				}
				else if (map[i][j] == Rocks) {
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
					if (season == Spring)
					{
						sprite.setTexture(FarmSpringTexture);
					}
					else if (season == Summer)
					{
						sprite.setTexture(FarmSummerTexture);
					}
					else if (season == Autumn)
					{
						sprite.setTexture(FarmAutumnTexture);
					}
					else if (season == Winter)
					{
						sprite.setTexture(FarmWinterTexture);
					}
				}
				else if (map[i][j] == DestroyTile) {
					sprite.setTexture(DestroyTexture);
				}
				else if (map[i][j] == LumberjackTile) {
					sprite.setTexture(LumberjackTexture);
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
		WheatText.setString("Wheat: "+std::to_string(resources.get_wheat()));
		StoneText.setString("Stone: " + std::to_string(resources.get_stone()));
		WoodText.setString("Wood: " + std::to_string(resources.get_wood()));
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
		window.draw(WheatText);
		window.draw(StoneText);
		window.draw(WoodText);
		window.draw(SelectedBuilding);
		window.draw(SelectedBuilding_number_of_workers);
	}
};
#endif