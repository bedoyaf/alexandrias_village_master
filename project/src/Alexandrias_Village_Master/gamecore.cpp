#include "gamecore.h"

void AlexandriasVillageMaster::AlexandriasVillageMaster::move_season()
{
	seasonIndex = (seasonIndex + 1) % 4;
	currentSeason = seasons[seasonIndex];
}

void AlexandriasVillageMaster::make_round_tick()
{
	work.villagers_action();
	structures.make_buildings_produce_resources(currentSeason);

	seasonTimer++;
	if (seasonInterval <= seasonTimer)
	{
		seasonTimer = 0;
		move_season();
	}
	Hunger();
}

void AlexandriasVillageMaster::Hunger()
{
	int numberOfVillagers = structures.get_number_of_working_villagers() + work.get_number_of_Idle_villagers();
	if (resources.get_food() < 0 && numberOfVillagers > 0)
	{
		int villagersToDelete = -1 * resources.get_food() / villagerHunger;
		if (villagersToDelete > numberOfVillagers) { villagersToDelete = numberOfVillagers; }
		villagersToDelete = work.kill_villagers(villagersToDelete);
		structures.kill_villagers(villagersToDelete);
	}
	else if (resources.get_food() < 0)
	{
		int food = resources.get_food();
		resources.add_food(-food);
	}
	resources.add_food(-numberOfVillagers);
}


void AlexandriasVillageMaster::Building_Button_Press(Job job, BuildingType type, TileType Tile, Structures_Manager& structures, int capacity)
{
	structures.try_adding_structure(Tile, job, type, capacity);
}


AlexandriasVillageMaster::AlexandriasVillageMaster(float tileSize, sf::RenderWindow& window_, sf::View& view_) :window(window_), view(view_), work(map, resources), structures(map, work, resources), screen(tileSize, map, resources, structures, window_, view_)
{
	map.generateMap();
}

void AlexandriasVillageMaster::run_game()
{
	while (window.isOpen()) {
		sf::Event event;
		while (window.pollEvent(event)) {
			if (event.type == sf::Event::Closed) {
				window.close();
			}
			if (event.type == sf::Event::KeyPressed && clock.getElapsedTime() >= cooldown) {
				if (state == None)
				{
					if (event.key.code == sf::Keyboard::R) {
						if (resources.get_food() >= villagerPrice) {
							resources.add_food(-villagerPrice);
							work.add_villager();
							structures.check_if_buildings_needs_workers();
						}
					}
					else if (event.key.code == sf::Keyboard::X)
					{
						make_round_tick();
					}
					else if (event.key.code == sf::Keyboard::Space && clock.getElapsedTime() >= cooldown)
					{
						paused = !paused;
					}
					else if (event.key.code == sf::Keyboard::M && structures.check_if_we_can_afford_building(Mill))
					{
						state = Placing;
						buildingBeingBuilt = Mill;
						spentResource = StoneR;
						amoutSpent = 20;
						Building_Button_Press(Miller, Mill, MillTile, structures, MillerCapacity);
					}
					else if (event.key.code == sf::Keyboard::F && structures.check_if_we_can_afford_building(Farm))
					{
						state = Placing;
						buildingBeingBuilt = Farm;
						spentResource = WoodR;
						amoutSpent = 10;
						Building_Button_Press(Farmer, Farm, FarmTile, structures, FarmerCapacity);
					}
					else if (event.key.code == sf::Keyboard::U && structures.check_if_we_can_afford_building(Mine))
					{
						state = Placing;
						buildingBeingBuilt = Mine;
						spentResource = WoodR;
						amoutSpent = 10;
						Building_Button_Press(Miner, Mine, MineTile, structures, MinerCapacity);
					}
					else if (event.key.code == sf::Keyboard::D)
					{
						state = Placing;
						buildingBeingBuilt = Destroy;
						Building_Button_Press(Unemployed, Destroy, DestroyTile, structures, UnemployedCapacity);
					}
					else if (event.key.code == sf::Keyboard::Z)
					{
						state = Placing;
						buildingBeingBuilt = Select;
						Building_Button_Press(Unemployed, Select, DestroyTile, structures, UnemployedCapacity);
					}
					else if (event.key.code == sf::Keyboard::L && structures.check_if_we_can_afford_building(LumberjackBuilding))
					{
						state = Placing;
						buildingBeingBuilt = LumberjackBuilding;
						spentResource = StoneR;
						amoutSpent = 10;
						Building_Button_Press(Lumberjack, LumberjackBuilding, LumberjackTile, structures, LumberjackCapacity);
					}
				}
				else if (state == Placing)
				{
					if (event.key.code == sf::Keyboard::Left) {
						structures.move_planned_structure(0, -1);
					}
					else if (event.key.code == sf::Keyboard::Right) {
						structures.move_planned_structure(0, 1);
					}
					else if (event.key.code == sf::Keyboard::Up) {
						structures.move_planned_structure(-1, 0);
					}
					else if (event.key.code == sf::Keyboard::Down) {
						structures.move_planned_structure(1, 0);
					}
					else if (event.key.code == sf::Keyboard::M && buildingBeingBuilt == Mill)
					{
						Building_Button_Press(Miller, Mill, MillTile, structures, MillerCapacity);
					}
					else if (event.key.code == sf::Keyboard::F && buildingBeingBuilt == Farm)
					{
						Building_Button_Press(Farmer, Farm, FarmTile, structures, FarmerCapacity);
					}
					else if (event.key.code == sf::Keyboard::U && buildingBeingBuilt == Mine)
					{
						Building_Button_Press(Miner, Mine, MineTile, structures, MinerCapacity);
					}
					else if (event.key.code == sf::Keyboard::D && buildingBeingBuilt == Destroy)
					{
						Building_Button_Press(Unemployed, Destroy, DestroyTile, structures, UnemployedCapacity);
					}
					else if (event.key.code == sf::Keyboard::Z && buildingBeingBuilt == Select)
					{
						Building_Button_Press(Unemployed, Select, DestroyTile, structures, UnemployedCapacity);
					}
					else if (event.key.code == sf::Keyboard::L && buildingBeingBuilt == LumberjackBuilding)
					{
						Building_Button_Press(Lumberjack, LumberjackBuilding, LumberjackTile, structures, LumberjackCapacity);
					}
					else if (event.key.code == sf::Keyboard::Escape) {
						if (spentResource == StoneR)
						{
							resources.add_stone(amoutSpent);
						}
						else if (spentResource == WoodR)
						{
							resources.add_wood(amoutSpent);
						}
						structures.stop_adding_structure();
					}
					if (!structures.is_adding_structure())
					{
						state = None;
						buildingBeingBuilt = NoBuilding;
						spentResource = NoResource;
						amoutSpent = 0;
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
				clock.restart();
			}
		}

		if (!paused)
		{
			currentTime = std::chrono::high_resolution_clock::now();
			elapsed = std::chrono::duration_cast<std::chrono::seconds>(currentTime - lastExecutionTime);
		}

		if (elapsed >= interval) {
			make_round_tick();
			lastExecutionTime = currentTime;
		}

		window.clear();

		screen.print_screen(currentSeason);

		window.display();
	}
}