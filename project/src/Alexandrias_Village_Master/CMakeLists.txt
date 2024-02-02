# CMakeList.txt: Projekt CMake pro Alexandrias_Village_Master, sem přidejte logiku zdrojového
# kódu a definic specifickou pro projekt.
#
cmake_minimum_required (VERSION 3.8)

# Pokud je to podporováno, povolte Opětovné načítání za provozu pro kompilátory MSVC.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project ("Alexandrias_Village_Master")

# Add the external library include directory
include_directories(libraries/AlexandriaVillageMaster)





# Přidejte zdrojový kód ke spustitelnému souboru tohoto projektu.

#add_executable (Alexandrias_Village_Master "Alexandrias_Village_Master.cpp" "Alexandrias_Village_Master.h")

add_executable(Alexandrias_Village_Master
    "Alexandrias_Village_Master.cpp"
    "map_generator.h"
    "constants.h"
    "villagers.h"
    # Add more source files if needed
 "map_generator.cpp")


# Set the output directory for the executable
set_target_properties(Alexandrias_Village_Master PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
)
if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET Alexandrias_Village_Master PROPERTY CXX_STANDARD 20)
endif()

# TODO: V případě potřeby přidejte testy a cíle instalace.
