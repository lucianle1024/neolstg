//
// Created by lucianle1024 on 26/8/26.
//

#ifndef NEOLSTG_COLLISION_HPP
#define NEOLSTG_COLLISION_HPP
#include "Script.hpp"
#include "../entities/Player.hpp"
#include "../entities/Enemy.hpp"
#include "../entities/Bullets.hpp"
#include "../entities/Item.hpp"
#include "../entities/VFX.hpp"

bool CheckCircleCollision(float x1, float y1, float r1, float x2, float y2, float r2);

void CheckCollision(Player& player, EnemyPool& enemy_pool,
                    BulletPool& player_bullet_pool, BulletPool& enemy_bullet_pool,
                    VFXPool& vfx_pool, ItemPool& item_pool, Script& script);

#endif //NEOLSTG_COLLISION_HPP
