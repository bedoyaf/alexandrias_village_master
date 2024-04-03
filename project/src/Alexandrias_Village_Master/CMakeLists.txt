# CMakeList.txt: Project CMake for Alexandrias_Village_Master
cmake_minimum_required(VERSION 3.8)

# Enable runtime type information for MSVC
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project(Alexandrias_Village_Master)

# Add the external library include directory
include_directories(libraries/AlexandriaVillageMaster)

# Add source files
set(SOURCES
    "Alexandrias_Village_Master.cpp"
    "map_generator.cpp"
    "constants.h"
    "villagers.h"
    "map_generator.h"
    # Add more source files if needed
)
find_package(SFML 2.5 COMPONENTS graphics REQUIRED)

# Create the executable
add_executable(Alexandrias_Village_Master ${SOURCES})

# Set the output directory for the executable
set_target_properties(Alexandrias_Village_Master PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
)

# Set C++ standard
if (CMAKE_VERSION VERSION_GREATER 3.12)
    set_property(TARGET Alexandrias_Village_Master PROPERTY CXX_STANDARD 20)
endif()

# Link SFML libraries provided by vcpkg
target_link_libraries(Alexandrias_Village_Master PRIVATE sfml-system sfml-network sfml-graphics sfml-window sfml-main)

# TODO: Add tests and installation targets if needed