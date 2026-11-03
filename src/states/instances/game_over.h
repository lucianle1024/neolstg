//
// Created by lucianle1024 on 14/9/26.
//

#ifndef NEOLSTG_GAME_OVER_H
#define NEOLSTG_GAME_OVER_H

#include "../../systems/assets.h"
#include <vector>
#include <string>

class GameManager;

class GameOver{
private:
    Assets& assets;

    std::vector <std::string> options = {"Restart", "Return to Menu"};
    int selectedIndex = 0;

public:
    GameOver(Assets& a) : assets(a) {}

    void Enter();
    void Update(float dt, GameManager& gm);
    void Draw();
};

#endif //NEOLSTG_GAME_OVER_H
