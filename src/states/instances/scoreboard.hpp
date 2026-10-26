//
// Created by lucianle1024 on 26/10/26.
//

#ifndef NEOLSTG_SCOREBOARD_HPP
#define NEOLSTG_SCOREBOARD_HPP

#include "../core/game_state.hpp"
#include "../../systems/assets.h"
#include "../../systems/score.h"

class Scoreboard : public GameState {
private:
    Assets& assets;
    ScoreSystem& scoreSystem;
public:
    Scoreboard(Assets& a, ScoreSystem& s) : assets(a), scoreSystem(s) {}

    void Enter() override;
    void Update(float dt, StateManager& sm) override;
    void Draw() override;
};

#endif //NEOLSTG_SCOREBOARD_HPP
