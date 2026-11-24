//
// Created by lucianle1024 on 3/9/26.
//

#include "../systems/assets.h"
#include "bullets.h"
#include "enemy.h"
#include <algorithm>
#include <cmath>

static const BulletSpriteInfo playerBulletTable[] = {
    // 0. Player shot
    {
        .srcX = 67,
        .srcY = 25,
        .frameW = 12,
        .frameH = 13,
        .hitboxR = 4.0f,
    },

    // 1. Homing shot
    {
        .srcX = 64,
        .srcY = 48,
        .frameW = 16,
        .frameH = 16,
        .hitboxR = 4.0f,
    },

    // 2. Forward shot
    {
        .srcX = 130,
        .srcY = 24,
        .frameW = 12,
        .frameH = 15,
        .hitboxR = 4.0f,
    },

    // 3. Forward shot
    {
        .srcX = 0,
        .srcY = 48,
        .frameW = 16,
        .frameH = 16,
        .hitboxR = 4.0f,
    }
};

static const BulletSpriteInfo enemyBulletTable[] = {
    {
        .srcX = 0,
        .srcY = 96,
        .frameW = 16, 
        .frameH = 16,
        .hitboxR = 4.0f,
    },

    {
        .srcX = 0,
        .srcY = 48,
        .frameW = 16,
        .frameH = 16,
        .hitboxR = 4.0f,
    },
};

const BulletSpriteInfo& GetPlayerBulletSprite(int type) {
    return playerBulletTable[type];
}

const BulletSpriteInfo& GetEnemyBulletSprite(int type) {
    return enemyBulletTable[type];
}

int SpawnBullets(
    BulletPool& pool,
    float x, float y,
    float vx, float vy,
    int frame, int type,
    std::span<const BulletStep> steps,
    float homingTurnRate, float homingDelay
) {
    if (pool.count >= BulletPool::MAX) return -1;

    const int i = pool.count;

    const auto& bulletProps = (pool.owner == BulletOwner::Enemy)
        ? GetEnemyBulletSprite(type)
        : GetPlayerBulletSprite(type);

    pool.x[i] = x;
    pool.y[i] = y;
    pool.vx[i] = vx;
    pool.vy[i] = vy;
    pool.radius[i] = bulletProps.hitboxR;
    pool.angle[i] = (vx != 0.0f || vy != 0.0f)
        ? std::atan2(vy, vx)
        : -PI / 2.0f;
    pool.frame[i] = frame;
    pool.type[i] = type;
    pool.damage[i] = 0;

    pool.timer[i] = 0.0f;
    pool.stepIndex[i] = 0;
    pool.transDuration[i] = 0.0f;

    // Clamp stepCount to MAX_STEPS so array never overflow
    uint8_t count = static_cast<uint8_t>(std::min<size_t>(steps.size(), BulletPool::MAX_STEPS));
    pool.stepCount[i] = count;

    for (size_t s = 0; s < count; ++s) {
        pool.steps[i][s] = steps[s];
    }

    pool.homing[i] = (homingTurnRate > 0.0f) ? 1 : 0;
    pool.homingTarget[i] = 0;
    pool.homingTurnRate[i] = homingTurnRate;
    pool.homingDelay[i] = homingDelay;
    pool.homingTimer[i] = 0.0f;

    pool.pierce[i] = 0;
    pool.hitCount[i] = 0;

    pool.count++;
    return i;
}

void SetBulletDamage(BulletPool& pool, int i, int damage) {
    if (i >= 0 && i < pool.count) {
        pool.damage[i] = damage;
    }
}

void SetBulletPiercing(BulletPool& pool, int i, bool piercing) {
    if (i >= 0 && i < pool.count) {
        pool.pierce[i] = piercing ? 1 : 0;
    }
}

bool BulletHasHit(const BulletPool& pool, int i, int enemyId) {
    for (int h = 0; h < static_cast<int>(pool.hitCount[i]); ++h) {
        if (pool.hitIds[h][i] == enemyId) return true;
    }
    return false;
}

void MarkBulletHit(BulletPool& pool, int i, int enemyId) {
    const int n = pool.hitCount[i];
    if (n < BulletPool::MAX_PIERCE_HITS) {
        pool.hitIds[n][i] = enemyId;
        pool.hitCount[i] = static_cast<uint8_t>(n + 1);
    }
}

void RemoveBullets(BulletPool& pool, int i) {
    pool.count--;

    pool.x[i] = pool.x[pool.count];
    pool.y[i] = pool.y[pool.count];
    pool.vx[i] = pool.vx[pool.count];
    pool.vy[i] = pool.vy[pool.count];
    pool.angle[i] = pool.angle[pool.count];
    pool.radius[i] = pool.radius[pool.count];
    pool.frame[i] = pool.frame[pool.count];
    pool.type[i] = pool.type[pool.count];
    pool.damage[i] = pool.damage[pool.count];

    pool.timer[i] = pool.timer[pool.count];
    pool.stepIndex[i] = pool.stepIndex[pool.count];
    pool.stepCount[i] = pool.stepCount[pool.count];
    pool.steps[i] = pool.steps[pool.count];

    pool.startSpeed[i] = pool.startSpeed[pool.count];
    pool.targetSpeed[i] = pool.targetSpeed[pool.count];
    pool.transDuration[i] = pool.transDuration[pool.count];
    pool.transTimer[i] = pool.transTimer[pool.count];

    pool.homing[i] = pool.homing[pool.count];
    pool.homingTarget[i] = pool.homingTarget[pool.count];
    pool.homingTurnRate[i] = pool.homingTurnRate[pool.count];
    pool.homingDelay[i] = pool.homingDelay[pool.count];
    pool.homingTimer[i] = pool.homingTimer[pool.count];

    pool.pierce[i] = pool.pierce[pool.count];
    pool.hitCount[i] = pool.hitCount[pool.count];
    for (auto& hitId : pool.hitIds) {
        hitId[i] = hitId[pool.count];
    }
}

static int FindNearestEnemyId(const EnemyPool& enemies, float x, float y) {
    int bestId = 0;
    float bestDistSq = 1e30f;

    for (int e = 0; e < enemies.count; e++) {
        const Enemy& enemy = enemies.enemies[e];
        if (!enemy.alive) continue;

        const float dx = enemy.x - x;
        const float dy = enemy.y - y;
        const float distSq = dx * dx + dy * dy;

        if (distSq < bestDistSq) {
            bestDistSq = distSq;
            bestId = enemy.id;
        }
    }

    return bestId;
}

static const Enemy* FindEnemyById(const EnemyPool& enemies, int id) {
    if (id == 0) return nullptr;

    for (int e = 0; e < enemies.count; e++) {
        if (enemies.enemies[e].id == id) {
            return &enemies.enemies[e];
        }
    }

    return nullptr;
}

void UpdateBullets(
    BulletPool& pool,
    float dt,
    float areaW, float areaH,
    float playerX, float playerY,
    Assets& assets,
    const EnemyPool* enemies
) {
    for (int i = pool.count - 1; i >= 0; i--) {
        pool.timer[i] += dt;

        // Check if the bullet still has pending steps
        if (pool.stepIndex[i] < pool.stepCount[i]) {
            const auto& step = pool.steps[i][static_cast<int>(pool.stepIndex[i])];

            if (pool.timer[i] >= step.delay) {
                if (!step.sfx.empty()) {
                    assets.PlaySFX(step.sfx, step.sfxCooldown);
                }

                // Calculate current speed & angle
                float currentSpeed = std::hypot(pool.vx[i], pool.vy[i]);
                float currentAngle = (currentSpeed > 0.001f)
                    ? std::atan2(pool.vy[i], pool.vx[i])
                    : pool.angle[i];

                // Apply speed
                float targetSpeed = (step.newSpeed >= 0.0f)
                    ? step.newSpeed
                    : currentSpeed;

                // Apply angle
                float targetAngle = currentAngle;
                switch (step.angleMode) {
                    case AngleChangeMode::AimPlayer:
                        targetAngle = std::atan2(playerY - pool.y[i], playerX - pool.x[i]);
                        break;
                    case AngleChangeMode::Absolute:
                        targetAngle = step.newAngle;
                        break;
                    case AngleChangeMode::Relative:
                        targetAngle = currentAngle + step.newAngle;
                        break;
                    case AngleChangeMode::Keep:
                    default:
                        break;
                }

                // Recompute velocity vector
                pool.angle[i] = targetAngle;

                // Smooth
                if (step.duration > 0.0f && step.newSpeed >= 0.0f) {
                    pool.startSpeed[i] = currentSpeed;
                    pool.targetSpeed[i] = targetSpeed;
                    pool.transDuration[i] = step.duration;
                    pool.transTimer[i] = 0.0f;
                }
                // Instant
                else {
                    pool.transDuration[i] = 0.0f;
                    pool.vx[i] = std::cos(targetAngle) * targetSpeed;
                    pool.vy[i] = std::sin(targetAngle) * targetSpeed;
                }


                // Change sprite / frame if specified
                if (step.newFrame >= 0) {
                    pool.frame[i] = step.newFrame;
                }
                if (step.newType >= 0) {
                    pool.type[i] = step.newType;
                    pool.radius[i] = (pool.owner == BulletOwner::Enemy)
                        ? GetEnemyBulletSprite(pool.type[i]).hitboxR
                        : GetPlayerBulletSprite(pool.type[i]).hitboxR;
                }

                // Advance to NEXT step and reset timer for relative timing
                pool.timer[i] = 0.0f;
                pool.stepIndex[i]++;
            }
        }

        // Active Smooth Speed Interpolation
        if (pool.transDuration[i] > 0.0f) {
            pool.transTimer[i] += dt;
            float t = std::min(pool.transTimer[i] / pool.transDuration[i], 1.0f);
            float speed = std::lerp(pool.startSpeed[i], pool.targetSpeed[i], t);

            pool.vx[i] = std::cos(pool.angle[i]) * speed;
            pool.vy[i] = std::sin(pool.angle[i]) * speed;

            if (t >= 1.0f) {
                pool.transDuration[i] = 0.0f;
            }
        }

        // Homing Steering
        if (pool.homing[i] && enemies != nullptr) {
            pool.homingTimer[i] += dt;

            if (pool.homingTimer[i] >= pool.homingDelay[i]) {
                const Enemy* target = FindEnemyById(*enemies, pool.homingTarget[i]);

                // Target died or was never acquired: pick the nearest alive enemy.
                if (target == nullptr || !target->alive) {
                    pool.homingTarget[i] = FindNearestEnemyId(*enemies, pool.x[i], pool.y[i]);
                    target = FindEnemyById(*enemies, pool.homingTarget[i]);
                }

                if (target != nullptr) {
                    const float desired = std::atan2(target->y - pool.y[i], target->x - pool.x[i]);
                    const float current = std::atan2(pool.vy[i], pool.vx[i]);

                    // Shortest signed angle difference in (-pi, pi).
                    float delta = desired - current;
                    delta = std::atan2(std::sin(delta), std::cos(delta));

                    const float maxTurn = pool.homingTurnRate[i] * dt;
                    const float turn = std::clamp(delta, -maxTurn, maxTurn);

                    const float newAngle = current + turn;

                    const float speed = std::hypot(pool.vy[i], pool.vx[i]);
                    pool.vx[i] = std::cos(newAngle) * speed;
                    pool.vy[i] = std::sin(newAngle) * speed;
                    pool.angle[i] = newAngle;
                }
            }
        }

        // Move bullet
        pool.x[i] += pool.vx[i] * dt;
        pool.y[i] += pool.vy[i] * dt;

        // Despawn offscreen
        if (pool.x[i] < -50.0f || pool.x[i] > areaW + 50.0f ||
            pool.y[i] < -50.0f || pool.y[i] > areaH + 50.0f) {
            RemoveBullets(pool, i);
        }
    }
}

void DrawBullets(const BulletPool& pool, Texture2D& sheet, BulletOwner owner) {
    for (int i = 0; i < pool.count; i++) {
        const auto& bulletProps = (owner == BulletOwner::Enemy)
            ? GetEnemyBulletSprite(pool.type[i])
            : GetPlayerBulletSprite(pool.type[i]);

        Rectangle src = {
            .x = bulletProps.srcX + static_cast<float>(pool.frame[i]) * bulletProps.frameW,
            .y = bulletProps.srcY,
            .width = bulletProps.frameW,
            .height = bulletProps.frameH
        };

        Rectangle dst = {
            .x = pool.x[i],
            .y = pool.y[i],
            .width = bulletProps.frameW,
            .height = bulletProps.frameH
        };

        Vector2 origin = {
            bulletProps.frameW / 2.0f,
            bulletProps.frameH / 2.0f
        };

        float rotation = pool.angle[i] * RAD2DEG + 90.0f;

        DrawTexturePro(sheet, src, dst, origin, rotation, WHITE);
    }
}

void DrawBulletsHitbox(const BulletPool& pool) {
    //Color color = (pool.owner == BulletOwner::Enemy) ? GREEN : RED;

    for (int i = 0; i < pool.count; i++) {
        DrawCircleLines(
            static_cast<int>(pool.x[i]),
            static_cast<int>(pool.y[i]),
            pool.radius[i],
            GREEN
        );
    }
}