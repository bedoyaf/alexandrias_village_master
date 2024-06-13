# Alexandria's Village Master
A console-based C++ game where players manage a village.
## Windows
### Prerequisites
Before you begin, ensure you have met the following requirements:
- **CMake**: Download and install [CMake](https://cmake.org/download/).
- **Visual Studio**: Download and install [Visual Studio](https://visualstudio.microsoft.com/).
- **Visual Stuido vcpkg addon**: Download and install vcpkg for Visual Studio
**Note:** This game is designed to work only on Windows.
### Getting Started
To get a local copy up and running, follow these simple example steps.
#### Clone the repository
```sh
git clone https://gitlab.mff.cuni.cz/teaching/nprg041/2023-24/skoda/bedoyaf.git
```
##### Open the bedoyaf\project\src\Alexandrias_Village_Master directory as a project in Visual Studio
##### Run the command in Visual Studio Terminal to install SFML.
```sh
vcpkg install
```
##### Build the project using these commands in the terminal, either Debug
```sh
cmake -S . -B .\out\build -DCMAKE_BUILD_TYPE=Debug
```
```sh
cmake --build .\out\build --config Debug
```
##### Or you can build Release
```sh
cmake -S . -B .\out\build -DCMAKE_BUILD_TYPE=Release
```
```sh
cmake --build .\out\build\Release --config Release
```

## Linux
### Prerequisites
Before you begin, ensure you have met the following requirements:
- **CMake**: Ensure CMake is installed.
- **SFML**: Install SFML using the following command:
  ```sh
  sudo dnf install SFML
  ```
### Getting Started
To get a local copy up and running, follow these steps.

#### Clone the repository
 ```sh
git clone https://gitlab.mff.cuni.cz/teaching/nprg041/2023-24/skoda/bedoyaf.git
 ```
#### Create and Navigate to the Build Directory
 ```sh
mkdir build
 ```
  ```sh
cd build
 ```
#### Generate the Build Files
 ```sh
cmake ..
 ```
#### Build the Project
 ```sh
make
 ```
## Controls
```sh
'R' key spawns villagers, they appear as R on the map
'X' Makes the game go for one turn.
'SPACE' key unpauses the game so every 3 second a turn passes.
'M' Builds Mills
'F' farmland
'U' mine
'L' lumberjack
'D' allows to select a building to be destroyed
'Z' allows to select a building to see workers
Placing/selecting buildings is done by the arrow keys and then pressing again the corresping key
```
## How to play the game
```sh
You need to gather resources to keep your village alive
Spawn villagers to work in your buildings, they consume food each round.
To make food you need to get wheat and get it processed in the mill.
List of what each building produces:
Mill: wheat->Food
Farm: Food
Mine: Stone
Lumbermill: Wood

What each building costs:
Mill: 20 stone
Farm: 10 Wood
Mine: 10 Wood
Lumbermill: 10 stone

and of course to spawn a villager you need 5 food, and to keep him alive 1 food each round

```
## About the code 

### Files
- **alexandrias_village_master.cpp**: just setups the game and runs it
- **gamecore.h**: runs the game loop and stores the rest
- **map_generator.h**: generates the game map, using perlin noise implementation I copied elsewhere, stores the game map
- **resource.h**: just stores and manages resources 
- **screen_generator.h**: at the end of the game loop it just draws the tiles
- **structure_manager.h**: manages the creation, deletion and other managements of buildings, also generates resources from those buildings by calling resource.h
- **villagers.h**: mainly manages villagers that are not yet working or are just on their way to work
And ofcourse each .h file has its .cpp implementation