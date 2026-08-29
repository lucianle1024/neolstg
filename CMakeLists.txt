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

add_executable(${PROJECT_NAME} main.cpp
        src/player.hpp
        src/bullets.hpp
        src/enemy.hpp
        src/collision.hpp
        src/vfx.hpp
        src/item.hpp
        src/hud.hpp)

file(COPY assets DESTINATION ${CMAKE_BINARY_DIR})
target_link_libraries(${PROJECT_NAME} PRIVATE
        raylib
)


