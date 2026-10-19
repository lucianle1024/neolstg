//
// Created by lucianle1024 on 6/9/26.
//

#ifndef NEOLSTG_PAUSE_HPP
#define NEOLSTG_PAUSE_HPP

#include "../core/game_state.hpp"
#include "../../systems/assets.h"
#include <vector>
#include <string>

class Pause : public GameState {
private:
    Assets& assets;

    std::vector <std::string> options = {"Resume", "Restart", "Quit"};
    int selectedIndex = 0;

public:
    Pause(Assets& a) : assets(a) {}

    void Enter() override;
    void Update(float dt, StateManager& sm) override;
    void Draw() override;
};

#endif //NEOLSTG_PAUSE_HPP
