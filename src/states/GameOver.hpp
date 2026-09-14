//
// Created by lucianle1024 on 14/9/26.
//

#ifndef NEOLSTG_GAMEOVER_HPP
#define NEOLSTG_GAMEOVER_HPP

#include "GameState.hpp"
#include "../systems/Assets.hpp"
#include <vector>
#include <string>

class GameOver : public GameState {
private:
    Assets& assets;

    std::vector <std::string> options = {"Restart", "Return to Menu"};
    int selected_index = 0;

public:
    GameOver(Assets& a) : assets(a) {}

    void Enter() override;
    void Update(float delta_t, StateManager& sm) override;
    void Draw() override;
};

#endif //NEOLSTG_GAMEOVER_HPP
