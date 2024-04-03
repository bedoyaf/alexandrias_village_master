#pragma once
#include <iostream>
#include <vector>
#include <sstream>
#include "constants.h";
#include <SFML/Graphics.hpp>
#include <algorithm>
#include "map_generator.h"
#include "Resources.h"


#ifndef screenGenerator
#define screenGenerator
class Screen 
{
private:
	int tileSize;
	sf::Texture VillagerTexture;
	sf::Texture GrassTexture;
	sf::Texture ControlsMenuTexture;
	sf::Texture ResourcesMenuTexture;
	sf::Texture MillTexture;
	sf::Texture DestroyTexture;
	sf::Text FoodText;
	sf::Text WoodText;
	sf::Text StoneText;
	sf::Font font;

public:
	Screen(int _tilesize)
	{
		tileSize = _tilesize;
		//textures
		if (!VillagerTexture.loadFromFile("textures/villager.png")) {
		}
		if (!GrassTexture.loadFromFile("textures/Grass.png")) {
		}
		if (!ControlsMenuTexture.loadFromFile("textures/Controls.png")) {
		}
		if (!ResourcesMenuTexture.loadFromFile("textures/Resources.png")) {
		}
		if (!MillTexture.loadFromFile("textures/Mill.png")) {
		}
		if (!DestroyTexture.loadFromFile("textures/Destroy.png")) {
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



	}
	void print_screen(Map& gamemapManager,sf::RenderWindow& window, sf::View& view, Resources& resources)
	{
		const int aspectRatio = 1;
		std::vector<std::vector<char>> map = gamemapManager.get_Visual_map();
		const int maxTileSize = 50; // Adjust this value as needed
		view.setSize(window.getSize().x, window.getSize().y);
		tileSize = std::min(tileSize, maxTileSize);
		sf::Vector2f centerPoint(window.getSize().x / 2, window.getSize().y / 2);
		view.setCenter(centerPoint);

		for (int i = 0; i < gameHeight; ++i) {                     //game map
			for (int j = 0; j < gameWidth; ++j) {
				sf::Sprite sprite;
				sprite.setPosition(j * tileSize, i * tileSize);
				if (map[i][j] == '.') {
					sprite.setTexture(GrassTexture);
				}
				else if (map[i][j] == 'R') {
					sprite.setTexture(VillagerTexture);
				}
				else if (map[i][j] == 'M') {
					sprite.setTexture(MillTexture);
				}
				else if (map[i][j] == 'D') {
					sprite.setTexture(DestroyTexture);
				}
				sprite.setPosition(j * tileSize, i * tileSize);
				sprite.setScale(tileSize / static_cast<float>(VillagerTexture.getSize().x), tileSize / static_cast<float>(VillagerTexture.getSize().y));
				window.draw(sprite);
			}
		}
		for (int i = 0; i < screenHeight; ++i) {                     //Controls Menu
			for (int j = gameWidth; j < screenWidth; ++j) {
				sf::Sprite sprite;
				sprite.setPosition(j * tileSize, i * tileSize);
			    sprite.setTexture(ControlsMenuTexture);
				sprite.setPosition(j * tileSize, i * tileSize);
				sprite.setScale(tileSize / static_cast<float>(ResourcesMenuTexture.getSize().x), tileSize / static_cast<float>(ResourcesMenuTexture.getSize().y));
				window.draw(sprite);
			}
		}
		for (int i = gameHeight; i < screenHeight; ++i) {                     //Resources Menu
			for (int j = 0; j < screenWidth; ++j) {
				sf::Sprite sprite;
				sprite.setPosition(j * tileSize, i * tileSize);
			    sprite.setTexture(ResourcesMenuTexture);
				sprite.setPosition(j * tileSize, i * tileSize);
				sprite.setScale(tileSize / static_cast<float>(ResourcesMenuTexture.getSize().x), tileSize / static_cast<float>(ResourcesMenuTexture.getSize().y));
				window.draw(sprite);
			}
		}

		FoodText.setString("Food: " + std::to_string(resources.get_food()));
		FoodText.setPosition(screenWidth * tileSize * 0.05, screenHeight * tileSize * 0.85);
		FoodText.setFont(font);
	 	window.draw(FoodText);
	}
};
#endif