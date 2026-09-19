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

add_executable(${PROJECT_NAME} src/main.cpp
        src/entities/Player.hpp
        src/entities/Bullets.hpp
        src/entities/Enemy.hpp
        src/systems/Collision.hpp
        src/entities/VFX.hpp
        src/entities/Item.hpp
        src/systems/HUD.hpp
        src/states/GameState.hpp
        src/states/GameState.cpp
        src/states/Menu.hpp
        src/states/Menu.cpp
        src/states/Playing.hpp
        src/states/Playing.cpp
        src/systems/Assets.hpp
        src/systems/Assets.cpp
        src/entities/Bullets.cpp
        src/entities/Enemy.cpp
        src/entities/Player.cpp
        src/entities/Item.cpp
        src/entities/VFX.cpp
        src/systems/Collision.cpp
        src/systems/HUD.cpp
        src/systems/Script.hpp
        src/systems/Script.cpp
        src/states/Pause.hpp
        src/states/Pause.cpp
        src/systems/Config.hpp
        src/states/GameOver.hpp
        src/states/GameOver.cpp
        src/entities/Bomb.hpp
        src/entities/Bomb.cpp
        src/entity_data/shot_data.h
        src/entities/shot.cpp
        src/entities/shot.h
)

#file(COPY assets DESTINATION ${CMAKE_BINARY_DIR})
target_include_directories(${PROJECT_NAME} PRIVATE ${LUAJIT_INCLUDE_DIRS})
target_link_libraries(${PROJECT_NAME} PRIVATE
        raylib
        sol2
        ${LUAJIT_LIBRARIES}
)


