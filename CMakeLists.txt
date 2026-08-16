cmake_minimum_required(VERSION 3.20)
project(neolstg C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_POLICY_VERSION_MINIMUM 3.5)

include(FetchContent)
FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG 5.0
)
FetchContent_MakeAvailable(raylib)

FetchContent_Declare(
    entt
    GIT_REPOSITORY https://github.com/skypjack/entt.git
    GIT_TAG v3.13.2
)
FetchContent_MakeAvailable(entt)

add_executable(${PROJECT_NAME} main.cpp src/components.hpp)
file(COPY assets DESTINATION ${CMAKE_BINARY_DIR})
target_link_libraries(${PROJECT_NAME} PRIVATE raylib EnTT::EnTT)

