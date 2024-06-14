#include <iostream>
#include <ctime>
#include <cstdlib>
#include <thread>
#include <chrono>
#include <chrono>
#include <time.h>
#include <SFML/Graphics.hpp>
#include <memory>

#include "gamecore.h"

int main() //just setups and runs the game
{
	sf::RenderWindow window(sf::VideoMode(800, 400), "Alexandrias Village Master");

	float tileSize = static_cast<float>(std::min(window.getSize().x / static_cast<float>(screenWidth), window.getSize().y / static_cast<float>(screenHeight)));
	sf::Vector2u windowSize = window.getSize();
	sf::View view;
	view.setSize(sf::Vector2f(static_cast<float>(windowSize.x), static_cast<float>(windowSize.y)));
	view.setCenter(sf::Vector2f(static_cast<float>(windowSize.x) / 2.0f, static_cast<float>(windowSize.y) / 2.0f));
	window.setView(view);
	AlexandriasVillageMaster game(tileSize, window, view);
	game.run_game();
}
