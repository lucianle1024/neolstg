//
// Created by lucianle1024 on 14/9/26.
//

#ifndef NEOLSTG_BOMB_H
#define NEOLSTG_BOMB_H

#include "player.h"
#include "enemy.h"
#include "vfx.h"
#include "../entity_data/bomb_data.h"
#include "../systems/script.h"

const BombTemplateInfo& GetBombTemplate(int index);
void ActivateBomb(Bomb& bomb, BombType type,
                  Player& player, BulletPool& enemyBulletPool);
void UpdateBomb(Bomb& bomb, EnemyPool& enemyPool,
                VFXPool& vfxPool, Script& script,
                float dt);
void DrawBomb(const Bomb& bomb);

#endif //NEOLSTG_BOMB_H
