# Alexandria's Village Master
A console-based C++ game where players manage a village.
## Prerequisites
Before you begin, ensure you have met the following requirements:
- **CMake**: Download and install [CMake](https://cmake.org/download/).
- **Visual Studio**: Download and install [Visual Studio](https://visualstudio.microsoft.com/).
**Note:** This game is designed to work only on Windows.
## Getting Started
To get a local copy up and running, follow these simple example steps.
### Clone the repository
```sh
git clone https://gitlab.mff.cuni.cz/teaching/nprg041/2023-24/skoda/bedoyaf.git
```
# Open the repository, go to the src, create a build directory, and navigate to it.
```sh
cd bedoyaf\project\src\Alexandrias_Village_Master
mkdir build
cd build
```
# Run the CMake command to generate a Visual Studio solution.
```sh
cmake ..
```
# Open the created solution in Visual Studio and run the program.
```sh
There right click the Alexandrias_Village_Master and click Set as Startup Project, then you can run it.
```
# Controls
```sh
'R' key spawns villagers, they appear as R on the map
'X' key makes all of them do theyr task.
'SPACE' key unpauses the game so every 3 second all of them do theyr task.
```
