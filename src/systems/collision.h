//
// Created by lucianle1024 on 26/8/26.
//

#ifndef NEOLSTG_COLLISION_H
#define NEOLSTG_COLLISION_H

#include "script.h"
#include "assets.h"
#include "debug.h"
#include "../entities/player.h"
#include "../entities/enemy.h"
#include "../entities/bullets.h"
#include "../entities/item.h"
#include "../entities/vfx.h"

bool CheckCircleCollision(float x1, float y1, float r1, float x2, float y2, float r2);

void CheckCollision(Player& player, EnemyPool& enemyPool,
                    BulletPool& playerBulletPool, BulletPool& enemyBulletPool,
                    VFXPool& vfxPool, ItemPool& itemPool,
                    Script& script, Assets& assets,
                    Debug& debug);

#endif //NEOLSTG_COLLISION_H
