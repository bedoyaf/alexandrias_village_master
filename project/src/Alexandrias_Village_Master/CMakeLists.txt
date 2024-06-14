# CMakeList.txt: Projekt CMake pro Alexandrias_Village_Master, sem přidejte logiku zdrojového
# kódu a definic specifickou pro projekt.
#
cmake_minimum_required (VERSION 3.8)

# Pokud je to podporováno, povolte Opětovné načítání za provozu pro kompilátory MSVC.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

# Set project name
project(Alexandrias_Village_Master)

set(CMAKE_PREFIX_PATH "${PROJECT_SOURCE_DIR}/vcpkg_installed/x64-windows/share/sfml")

set(CMAKE_INSTALL_BINDIR ${CMAKE_INSTALL_PREFIX})
set(CMAKE_CXX_STANDARD 20)

# Add executable
set(
    "alexandrias_Village_Master.cpp.cpp"
    "gamecore.cpp"
    "gamecore.h"
    "screen_generator.cpp"
    "map_generator.cpp"
    "villager.cpp"
    "structure_manager.cpp"
    "constants.h"
    "villagers.h"
    "map_generator.h"
    "screen_generator.h"
    "structure_manager.h"
    "resources.h"
    "resources.cpp"
    # Add more source files if needed
)

add_executable(Alexandrias_Village_Master

"alexandrias_village_master.cpp"
    "constants.h"
    "villagers.h"
    "map_generator.h"
    "screen_generator.h"
    "structure_manager.h"
    "resources.h"
    "resources.cpp"

 "gamecore.h" "gamecore.cpp" "structure_manager.cpp" "villager.cpp" "map_generator.cpp" "screen_generator.cpp" "resources.cpp")

target_link_libraries(Alexandrias_Village_Master PRIVATE sfml-graphics sfml-window sfml-system)
if(WIN32)
    find_package(SFML COMPONENTS graphics window system REQUIRED)
    set(SFML_ROOT "${PROJECT_SOURCE_DIR}/vcpkg_installed/x64-windows")

    # Only copy SFML DLL files in Debug mode
    if(CMAKE_BUILD_TYPE STREQUAL "Debug")
        file(GLOB SFML_DLLS "${SFML_ROOT}/debug/bin/*.dll")
        foreach(DLL ${SFML_DLLS})
            add_custom_command(TARGET Alexandrias_Village_Master POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different
                    "${DLL}"
                    $<TARGET_FILE_DIR:Alexandrias_Village_Master>
                COMMENT "Copying ${DLL} to $<TARGET_FILE_DIR:Alexandrias_Village_Master>"
            )
        endforeach()

        add_custom_command(TARGET Alexandrias_Village_Master POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_directory
                "${PROJECT_SOURCE_DIR}/vcpkg_installed/vcpkg/pkgs/sfml_x64-windows/debug/bin/"
                $<TARGET_FILE_DIR:Alexandrias_Village_Master>
            COMMAND_EXPAND_LISTS
        )
    endif()

    if(CMAKE_BUILD_TYPE STREQUAL "Release")
        add_custom_command(TARGET Alexandrias_Village_Master POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_directory
                "${PROJECT_SOURCE_DIR}/vcpkg_installed/vcpkg/pkgs/sfml_x64-windows/bin/"
                $<TARGET_FILE_DIR:Alexandrias_Village_Master>
            COMMAND_EXPAND_LISTS
        )
    endif()

    # Copy freetype, zlib, brotli, libpng, bzip2 DLL files
    add_custom_command(TARGET Alexandrias_Village_Master POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${PROJECT_SOURCE_DIR}/vcpkg_installed/vcpkg/pkgs/freetype_x64-windows/bin/"
            $<TARGET_FILE_DIR:Alexandrias_Village_Master>
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${PROJECT_SOURCE_DIR}/vcpkg_installed/vcpkg/pkgs/zlib_x64-windows/bin/"
            $<TARGET_FILE_DIR:Alexandrias_Village_Master>
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${PROJECT_SOURCE_DIR}/vcpkg_installed/vcpkg/pkgs/brotli_x64-windows/bin/"
            $<TARGET_FILE_DIR:Alexandrias_Village_Master>
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${PROJECT_SOURCE_DIR}/vcpkg_installed/vcpkg/pkgs/libpng_x64-windows/bin/"
            $<TARGET_FILE_DIR:Alexandrias_Village_Master>
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${PROJECT_SOURCE_DIR}/vcpkg_installed/vcpkg/pkgs/bzip2_x64-windows/bin/"
            $<TARGET_FILE_DIR:Alexandrias_Village_Master>
        COMMAND_EXPAND_LISTS
    )
endif()

add_custom_command(TARGET Alexandrias_Village_Master POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory
            $<TARGET_FILE_DIR:Alexandrias_Village_Master>/textures
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${PROJECT_SOURCE_DIR}/textures"
            $<TARGET_FILE_DIR:Alexandrias_Village_Master>/textures
)