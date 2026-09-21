//
// Created by lucianle1024 on 3/9/26.
//

#ifndef NEOLSTG_PLAYING_HPP
#define NEOLSTG_PLAYING_HPP

#include "game_state.hpp"
#include "../systems/assets.h"
#include "../systems/script.h"
#include "../entities/player.h"
#include "../entities/bullets.h"
#include "../entities/enemy.h"
#include "../entities/vfx.h"
#include "../entities/item.h"
#include "../entities/bomb.h"

class Playing : public GameState {
private:
    Assets& assets;
    Script script;

    Player player;
    EnemyPool enemyPool;
    BulletPool playerBulletPool;
    BulletPool enemyBulletPool;
    VFXPool vfxPool;
    ItemPool itemPool;
    Bomb bomb;
    Shot shot;

public:
    Playing(Assets& a) : assets(a) {}

    void Enter() override;
    void Update(float dt, StateManager& sm) override;
    void Draw() override;
    void Exit() override;
    void Reset() override;
};

#endif //NEOLSTG_PLAYING_HPP
