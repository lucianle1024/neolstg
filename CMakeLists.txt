cmake_minimum_required(VERSION 3.20)
project(neolstg C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_POLICY_VERSION_MINIMUM 3.5)

include(FetchContent)

# raylib
FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG 5.0
)
FetchContent_MakeAvailable(raylib)

# LuaJIT
find_package(PkgConfig QUIET)
if (PKG_CONFIG_FOUND)
    pkg_check_modules(LUAJIT luajit)
endif()

if (NOT LUAJIT_FOUND)
    find_path(LUAJIT_INCLUDE_DIRS
        NAMES lua.hpp lua.h
        PATHS
            "$ENV{LUAJIT_DIR}"
            "$ENV{USERPROFILE}/scoop/apps/luajit/current"
            "C:/msys64/mingw64"
        PATH_SUFFIXES
            include/luajit-2.1
            include/luajit-2.0
            include/lua5.1
            include/lua
            include
    )

    find_library(LUAJIT_LIBRARIES
        NAMES luajit-5.1 luajit lua51 libluajit-5.1
        PATHS
            "$ENV{LUAJIT_DIR}"
            "$ENV{USERPROFILE}/scoop/apps/luajit/current"
            "C:/msys64/mingw64"
        PATH_SUFFIXES
            lib
            bin
    )

    if (LUAJIT_INCLUDE_DIRS AND LUAJIT_LIBRARIES)
        set(LUAJIT_FOUND TRUE)
        message(STATUS "Found LuaJIT: ${LUAJIT_LIBRARIES} (includes: ${LUAJIT_INCLUDE_DIRS})")
    endif()
endif()

if (NOT LUAJIT_FOUND)
    message(FATAL_ERROR "Could NOT find LuaJIT. Please install LuaJIT or set LUAJIT_DIR.")
endif()

# sol2
FetchContent_Declare(
    sol2
    GIT_REPOSITORY https://github.com/ThePhD/sol2.git
    GIT_TAG develop
)
FetchContent_MakeAvailable(sol2)

# nlohmann_json
FetchContent_Declare(
    nlohmann_json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.11.3
)
FetchContent_MakeAvailable(nlohmann_json)

add_executable(${PROJECT_NAME}
        src/entities/bomb.cpp
        src/entities/bomb.h
        src/entities/bullets.cpp
        src/entities/bullets.h
        src/entities/enemy.cpp
        src/entities/enemy.h
        src/entities/item.cpp
        src/entities/item.h
        src/entities/player.cpp
        src/entities/player.h
        src/entities/shot.cpp
        src/entities/shot.h
        src/entities/vfx.cpp
        src/entities/vfx.h
        src/entity_data/bomb_data.h
        src/entity_data/bullets_data.h
        src/entity_data/enemy_data.h
        src/entity_data/item_data.h
        src/entity_data/player_data.h
        src/entity_data/shot_data.h
        src/entity_data/vfx_data.h
        src/main/main.cpp
        src/states/instances/game_over.cpp
        src/states/instances/game_over.h
        src/states/instances/playing.cpp
        src/states/instances/playing.h
        src/states/instances/menu.cpp
        src/states/instances/menu.h
        src/systems/assets.cpp
        src/systems/assets.h
        src/systems/collision.cpp
        src/systems/collision.h
        src/systems/config.h
        src/systems/hud.cpp
        src/systems/hud.h
        src/systems/script.cpp
        src/systems/script.h
        src/systems/score.h
        src/systems/score.cpp
        src/systems/bg.h
        src/systems/bg.cpp
        src/systems/debug.h
        src/systems/debug.cpp
        src/states/core/state_shared.h
        src/states/core/state_shared.cpp
        src/systems/game_settings.h
        src/systems/game_settings.cpp
        src/states/instances/settings.h
        src/states/instances/settings.cpp
        src/states/instances/scoreboard.h
        src/states/instances/scoreboard.cpp
        src/systems/hotloader.h
        src/systems/hotloader.cpp
        src/states/core/game_mode.h
        src/states/core/game_manager.h
        src/states/core/game_manager.cpp
        src/states/instances/shot_select.h
        src/states/instances/shot_select.cpp
        src/systems/props.h
        src/systems/props.cpp
        src/systems/data.h
        src/systems/data.cpp
        src/systems/stats.cpp
        src/systems/stats.h
)

#file(COPY assets DESTINATION ${CMAKE_BINARY_DIR})
target_include_directories(${PROJECT_NAME} PRIVATE ${LUAJIT_INCLUDE_DIRS})
target_link_libraries(${PROJECT_NAME} PRIVATE
        raylib
        sol2
        nlohmann_json::nlohmann_json
        ${LUAJIT_LIBRARIES}
)

if (WIN32)
    find_file(LUAJIT_DLL
        NAMES lua51.dll luajit.dll
        PATHS
            "$ENV{LUAJIT_DIR}"
            "$ENV{USERPROFILE}/scoop/apps/luajit/current"
            "C:/msys64/mingw64"
        PATH_SUFFIXES
            bin
            lib
    )
    if (LUAJIT_DLL)
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${LUAJIT_DLL}"
            "$<TARGET_FILE_DIR:${PROJECT_NAME}>"
            COMMENT "Copying LuaJIT DLL to build directory"
        )
    endif()
endif()
