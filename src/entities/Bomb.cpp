//
// Created by lucianle1024 on 14/9/26.
//

#include "Bomb.hpp"
#include "../systems/Config.hpp"
#include <cmath>

static const BombTemplateInfo bomb_array[] {
    {},
    {
        .duration = 3.0f,
        .tick_rate = 0.1f,
        .damage = 100,
        .clear_bullets = true
    },
};

const BombTemplateInfo& GetBombTemplate(int index) {
    return bomb_array[index];
}

void ActivateBomb(Bomb& bomb, BombType type, Player& player, BulletPool& enemy_bullet_pool) {
    const auto& info = GetBombTemplate(static_cast<int>(type));
    bomb.type = type;
    bomb.active = true;
    bomb.timer = info.duration;
    bomb.tick = 0.0f;

    if (GetBombTemplate(static_cast<int>(bomb.type)).clear_bullets) {
        enemy_bullet_pool.count = 0;
    }

    player.invincible = true;
    player.inv_timer = info.duration;
}

void UpdateBomb(Bomb& bomb, EnemyPool& enemy_pool, VFXPool& vfx_pool, ItemPool& item_pool, float delta_t) {
    if (!bomb.active) return;

    const auto& info = GetBombTemplate(static_cast<int>(bomb.type));

    bomb.timer -= delta_t;
    bomb.tick  -= delta_t;

    if (bomb.tick <= 0.0f) {
        bomb.tick = info.tick_rate;

        // Temp (will refactor)
        for (int i = 0; i < enemy_pool.count; i++) {
            auto& e = enemy_pool.enemies[i];
            if (!e.alive) continue;

            e.current_hp -= info.damage;
            e.flash_timer = 0.05f;

            if (e.current_hp <= 0) {
                e.alive = false;
                vfx_pool.SpawnVFX(VFXType::EnemyDead, e.x, e.y);
                item_pool.SpawnItem(ItemType::Power, e.x, e.y);
                item_pool.SpawnItem(ItemType::Score, e.x, e.y + 15.0f);
            }
        }
    }

    if (bomb.timer <= 0.0f) {
        bomb.active = false;
    }
}

void DrawBomb(const Bomb& bomb) {
    if (!bomb.active) return;

    const auto& info = GetBombTemplate(static_cast<int>(bomb.type));
    float progress = bomb.timer / info.duration; // Goes from 1.0 down to 0.0

    float alpha_factor = 0.0f;

    // Fade in for the first half, fade out for the second half
    if (progress > 0.5f) {
        alpha_factor = (1.0f - progress) * 2.0f;  // Fade in
    } else {
        alpha_factor = progress * 2.0f;           // Fade out
    }

    float steps = 30.0f;
    alpha_factor = std::floor(alpha_factor * steps + 0.5f) / steps;

    auto alpha = static_cast<unsigned char>(alpha_factor * 255);

    BeginBlendMode(BLEND_ADDITIVE);
        DrawRectangle(0, 0, Config::canvas_w, Config::canvas_h, {255, 255, 255, alpha});
    EndBlendMode();
}


