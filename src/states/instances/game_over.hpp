//
// Created by lucianle1024 on 14/9/26.
//

#ifndef NEOLSTG_GAME_OVER_HPP
#define NEOLSTG_GAME_OVER_HPP

#include "../core/game_state.hpp"
#include "../../systems/assets.h"
#include <vector>
#include <string>

class GameOver : public GameState {
private:
    Assets& assets;

    std::vector <std::string> options = {"Restart", "Return to Menu"};
    int selectedIndex = 0;

public:
    GameOver(Assets& a) : assets(a) {}

    void Enter() override;
    void Update(float dt, StateManager& sm) override;
    void Draw() override;
};

#endif //NEOLSTG_GAME_OVER_HPP
