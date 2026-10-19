//
// Created by lucianle1024 on 14/9/26.
//

#include "bomb.h"
#include "../systems/config.h"
#include <cmath>

static const BombTemplateInfo bombTable[] {
    {},

    {
        .duration = 3.0f,
        .tickRate = 0.1f,
        .damage = 100,
        .clearBullets = true
    },
};

const BombTemplateInfo& GetBombTemplate(int index) {
    return bombTable[index];
}

void ActivateBomb(
    Bomb& bomb,
    BombType type,
    Player& player,
    BulletPool& enemyBulletPool
) {
    const auto& bombProps = GetBombTemplate(static_cast<int>(type));
    bomb.type = type;
    bomb.active = true;
    bomb.timer = bombProps.duration;
    bomb.tick = 0.0f;

    if (GetBombTemplate(static_cast<int>(bomb.type)).clearBullets) {
        ClearBullets(enemyBulletPool);
    }

    player.invincible = true;
    player.invTimer = bombProps.duration;
}

void UpdateBomb(
    Bomb& bomb,
    EnemyPool& enemyPool,
    VFXPool& vfxPool,
    Script& script,
    float dt
) {
    if (!bomb.active) return;

    const auto& bombProps = GetBombTemplate(static_cast<int>(bomb.type));

    bomb.timer -= dt;
    bomb.tick -= dt;

    if (bomb.tick <= 0.0f) {
        bomb.tick = bombProps.tickRate;

        // Temp (will refactor)
        for (int i = 0; i < enemyPool.count; i++) {
            auto& e = enemyPool.enemies[i];
            if (!e.alive) continue;

            e.currentHP -= bombProps.damage;
            e.flashTimer = 0.05f;

            if (e.currentHP <= 0) {
                e.alive = false;
                SpawnVFX(vfxPool, VFXType::EnemyDead, e.x, e.y);
                script.OnEnemyDeath(e.id, static_cast<int>(e.type), e.x, e.y);
            }
        }
    }

    if (bomb.timer <= 0.0f) {
        bomb.active = false;
    }
}

void DrawBomb(const Bomb& bomb) {
    if (!bomb.active) return;

    const auto& bombProps = GetBombTemplate(static_cast<int>(bomb.type));
    float progress = bomb.timer / bombProps.duration; // Goes from 1.0 down to 0.0

    float alphaFactor = 0.0f;

    // Fade in for the first half, fade out for the second half
    if (progress > 0.5f) {
        alphaFactor = (1.0f - progress) * 2.0f;  // Fade in
    } else {
        alphaFactor = progress * 2.0f;           // Fade out
    }

    float steps = 30.0f;
    alphaFactor = std::floor(alphaFactor * steps + 0.5f) / steps;

    auto alpha = static_cast<unsigned char>(alphaFactor * 255);

    BeginBlendMode(BLEND_ADDITIVE);
        DrawRectangle(
            0, 0,
            Config::CANVAS_W, Config::CANVAS_H,
            {255, 255, 255, alpha}
        );
    EndBlendMode();
}


