//
// Created by lucianle1024 on 9/11/26.
//

#ifndef NEOLSTG_GAME_CLEAR_H
#define NEOLSTG_GAME_CLEAR_H

#include "../../systems/assets.h"
#include <vector>
#include <string>

class GameManager;

class GameClear {
private:
    Assets& assets;
    std::vector<std::string> options = {
        "View Scoreboard",
        "Return to Menu"
    };
    int selectedIndex = 0;

public:
    GameClear(Assets& a) : assets(a) {}

    void Enter();
    void Update(float dt, GameManager& gm);
    void Draw();
};

#endif //NEOLSTG_GAME_CLEAR_H
