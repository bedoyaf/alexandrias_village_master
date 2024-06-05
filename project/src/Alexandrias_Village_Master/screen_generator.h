#pragma once
#include <iostream>
#include <vector>
#include <sstream>
#include "constants.h"
#include <SFML/Graphics.hpp>
#include <algorithm>
#include "map_generator.h"
#include "Resources.h"
#include "structure_manager.h"
#include <filesystem>

#ifndef screenGenerator
#define screenGenerator

class Screen {
private:
    Resources& resources;
    Map& mapManager;
    Structures_Manager& structures;
    sf::RenderWindow& window;
    sf::View& view;

    float tileSize;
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
    Screen(float _tilesize, Map& map_, Resources& resources_, Structures_Manager& structures_, sf::RenderWindow& window_, sf::View& view_);

    void print_screen(Season season);
};

#endif
