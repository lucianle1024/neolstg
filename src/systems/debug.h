//
// Created by lucianle1024 on 15/10/26.
//

#ifndef NEOLSTG_DEBUG_H
#define NEOLSTG_DEBUG_H

#include <string>
#include "assets.h"
#include "../entities/bullets.h"
#include "../entities/enemy.h"
#include "../entities/player.h"
#include "../systems/bg.h"

struct Debug {
    bool allow = true;
    bool active = false;
    bool pause = false;
    bool invincible = false;
    bool hit = false;
};

void HandleDebugInput(Debug& debug);
void DrawDebugHUD(const Debug& debug, Assets& assets, const std::string& currentState);
void DrawDebugHUDPlaying(Assets& assets,
                         const Debug& debug,
                         int stageIndex,
                         int stageFrames,
                         const BG& bg,
                         const EnemyPool& enemyPool,
                         const BulletPool& enemyBulletPool,
                         const Player& player);

#endif //NEOLSTG_DEBUG_H
