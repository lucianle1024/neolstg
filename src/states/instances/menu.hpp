//
// Created by lucianle1024 on 2/9/26.
//

#ifndef NEOLSTG_MENU_HPP
#define NEOLSTG_MENU_HPP
#include "../core/game_state.hpp"
#include "../../systems/assets.h"
#include <vector>
#include <string>

class Menu : public GameState {
private:
    Assets& assets;

    std::vector<std::string> options = {
        "Start",
        "Scoreboard",
        "Settings",
        "Quit"
    };

    int selectedIndex = 0;

public:
    Menu(Assets& a) : assets(a) {}

    void Enter() override;
    void Update(float dt, StateManager& sm) override;
    void Draw() override;
};
#endif //NEOLSTG_MENU_HPP
