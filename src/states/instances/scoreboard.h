//
// Created by lucianle1024 on 26/10/26.
//

#ifndef NEOLSTG_SCOREBOARD_H
#define NEOLSTG_SCOREBOARD_H

#include "../../systems/assets.h"
#include "../../systems/score.h"

class GameManager;

class Scoreboard {
private:
    Assets& assets;
    ScoreSystem& scoreSystem;
public:
    Scoreboard(Assets& a, ScoreSystem& s) : assets(a), scoreSystem(s) {}

    void Enter();
    void Update(float dt, GameManager& gm);
    void Draw();
};

#endif //NEOLSTG_SCOREBOARD_H
