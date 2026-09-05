//
// Created by lucianle1024 on 2/9/26.
//

#ifndef NEOLSTG_MENU_HPP
#define NEOLSTG_MENU_HPP
#include "GameState.hpp"
#include "../systems/Assets.hpp"
#include <vector>
#include <string>

class Menu : public GameState {
private:
    Assets& assets;

    std::vector<std::string> options = {"Start", "Quit"};
    int selected_index = 0;

public:
    Menu(Assets& a) : assets(a) {}

    void Enter() override;
    void Update(float delta_t, StateManager& sm) override;
    void Draw() override;
};
#endif //NEOLSTG_MENU_HPP
