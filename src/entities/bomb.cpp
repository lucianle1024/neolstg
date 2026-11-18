//
// Created by lucianle1024 on 14/9/26.
//

#include "bomb.h"
#include "../systems/config.h"
#include <cmath>
#include "raymath.h"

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

            EnemyDamageResult result = DamageEnemy(e, bombProps.damage);
            if (result != EnemyDamageResult::Ignored) {
                e.flashTimer = 0.05f;
            }

            if (result == EnemyDamageResult::PhaseCleared) {
                script.OnBossPhaseCleared(e.id, e.boss.phaseIndex + 1);
            }
            else if (result == EnemyDamageResult::Died) {
                SpawnVFX(vfxPool, VFXType::EnemyDead, e.x, e.y);
                script.OnEnemyDeath(e.id, e.x, e.y);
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

    // Fade in for the first half, fade out for the second half
    float alphaFactor = (progress > 0.5f)
        // Fade in
        ? Remap(
            progress,
            1.0f, 0.5f, // Progress factor
            0.0f, 1.0f // Alpha factor
        ) 
        // Fade out
        : Remap(
            progress,
            0.5f, 0.0f,
            1.0f, 0.0f
        );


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


