//
// Created by lucianle1024 on 14/9/26.
//

#ifndef NEOLSTG_BOMB_HPP
#define NEOLSTG_BOMB_HPP

#include "Player.hpp"
#include "Enemy.hpp"
#include "VFX.hpp"
#include "../systems/Script.hpp"

enum class BombType {
    Placeholder,
    Bomb1
};

struct BombTemplateInfo {
    float duration, tick_rate;
    int damage;
    bool clear_bullets;
};

struct Bomb {
    BombType type = BombType::Placeholder;
    bool active = false;
    float timer = 0.0f;
    float tick = 0.0f;
};

const BombTemplateInfo& GetBombTemplate(int index);

void ActivateBomb(Bomb& bomb, BombType type, Player& player, BulletPool& enemy_bullet_pool);

void UpdateBomb(Bomb& bomb, EnemyPool& enemy_pool, VFXPool& vfx_pool, Script& script, float delta_t);

void DrawBomb(const Bomb& bomb);

#endif //NEOLSTG_BOMB_HPP
