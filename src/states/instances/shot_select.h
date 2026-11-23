//
// Created by lucianle1024 on 23/11/26.
//

#ifndef NEOLSTG_SHOT_SELECT_H
#define NEOLSTG_SHOT_SELECT_H

#include "../../systems/assets.h"
#include <vector>
#include <string>

class GameManager;

class ShotSelect {
private:
    Assets& assets;

    std::vector<std::string> options = {
        "Homing",
        "Forward",
        "Spread"
    };

    int selectedIndex = 0;

public:
    ShotSelect(Assets& a) : assets(a) {}

    void Enter();
    void Update(float dt, GameManager& gm);
    void Draw();
};

#endif //NEOLSTG_SHOT_SELECT_H