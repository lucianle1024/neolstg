//
// Created by lucianle1024 on 25/8/26.
//

#ifndef NEOLSTG_PLAYER_H
#define NEOLSTG_PLAYER_H

#include <raylib.h>
#include "bullets.h"
#include "../entity_data/player_data.h"
#include "../systems/assets.h"

const PlayerTemplateInfo& GetPlayerTemplate(int index);
void RespawnPlayer(Player& p, float canvasW, float canvasH);
void UpdatePlayer(
    Player& p,
    BulletPool& playerBulletPool,
    float dt,
    float canvasW,
    float canvasH,
    Assets& assets
);
void DrawPlayer(const Player& p, Texture2D& sheet);
void DrawPlayerHitbox(const Player& p);
void PlayerShoot(const Player& p, BulletPool& pool);

#endif //NEOLSTG_PLAYER_H
