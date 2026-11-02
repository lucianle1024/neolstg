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
find_package(PkgConfig REQUIRED)
pkg_check_modules(LUAJIT REQUIRED luajit)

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
        src/main.cpp
        src/states/instances/game_over.cpp
        src/states/instances/game_over.hpp
        src/states/instances/pause.cpp
        src/states/instances/pause.hpp
        src/states/instances/playing.cpp
        src/states/instances/playing.hpp
        src/states/core/game_state.cpp
        src/states/core/game_state.hpp
        src/states/instances/menu.cpp
        src/states/instances/menu.hpp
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
        src/states/instances/settings.hpp
        src/states/instances/settings.cpp
        src/states/instances/scoreboard.hpp
        src/states/instances/scoreboard.cpp
        src/systems/hotloader.h
        src/systems/hotloader.cpp
)

#file(COPY assets DESTINATION ${CMAKE_BINARY_DIR})
target_include_directories(${PROJECT_NAME} PRIVATE ${LUAJIT_INCLUDE_DIRS})
target_link_libraries(${PROJECT_NAME} PRIVATE
        raylib
        sol2
        nlohmann_json::nlohmann_json
        ${LUAJIT_LIBRARIES}
)
