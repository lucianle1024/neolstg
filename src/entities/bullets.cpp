//
// Created by lucianle1024 on 3/9/26.
//

#include "bullets.h"

static const BulletSpriteInfo playerBulletTable[] = {
    // 0. Player shot
    {
        .srcX = 67,
        .srcY = 25,
        .frameW = 12,
        .frameH = 13,
        .damage = 1
    },

    // 1. Forward shot
    {
        .srcX = 64,
        .srcY = 48,
        .frameW = 16,
        .frameH = 16,
        .damage = 2
    }
};

static const BulletSpriteInfo enemyBulletTable[] = {
    {.srcX = 0,
        .srcY = 23,
        .frameW = 16, 
        .frameH = 16,
        .damage = 1
    },
};

const BulletSpriteInfo& GetPlayerBulletSprite(int type) {
    return playerBulletTable[type];
}

const BulletSpriteInfo& GetEnemyBulletSprite(int type) {
    return enemyBulletTable[type];
}

void SpawnBullets(BulletPool& pool,
                  float x, float y, float vx, float vy,
                  float r, int f, int t) {
    if (pool.count >= BulletPool::MAX) return;
    pool.x[pool.count] = x;
    pool.y[pool.count] = y;
    pool.vx[pool.count] = vx;
    pool.vy[pool.count] = vy;
    pool.radius[pool.count] = r;
    pool.frame[pool.count] = f;
    pool.type[pool.count] = t;
    pool.count++;
}

void RemoveBullets(BulletPool& pool, int i) {
    pool.count--;
    pool.x[i] = pool.x[pool.count];
    pool.y[i] = pool.y[pool.count];
    pool.vx[i] = pool.vx[pool.count];
    pool.vy[i] = pool.vy[pool.count];
    pool.radius[i] = pool.radius[pool.count];
    pool.frame[i] = pool.frame[pool.count];
    pool.type[i] = pool.type[pool.count];
}

void UpdateBullets(BulletPool& pool, float dt, float canvasW, float canvasH) {
    for (int i = pool.count - 1; i >= 0; i--) {
        pool.x[i] += pool.vx[i] * dt;
        pool.y[i] += pool.vy[i] * dt;

        if (pool.x[i] < -50.0f || pool.x[i] > canvasW + 50.0f ||
            pool.y[i] < -50.0f || pool.y[i] > canvasH + 50.0f) {
            RemoveBullets(pool, i);
        }
    }
}

void DrawBullets(const BulletPool& pool, Texture2D& sheet, BulletOwner owner, bool showHitbox = false) {
    for (int i = 0; i < pool.count; i++) {
        const auto& bulletProps = (owner == BulletOwner::Player)
            ? GetPlayerBulletSprite(pool.type[i])
            : GetEnemyBulletSprite(pool.type[i]);

        Rectangle src = {
            .x = bulletProps.srcX + static_cast<float>(pool.frame[i]) * bulletProps.frameW,
            .y = bulletProps.srcY,
            .width = bulletProps.frameW,
            .height = bulletProps.frameH
        };

        Rectangle dst = {
            .x = pool.x[i] - bulletProps.frameW / 2.0f,
            .y = pool.y[i] - bulletProps.frameH / 2.0f,
            .width = bulletProps.frameW,
            .height = bulletProps.frameH
        };

        DrawTexturePro(
            sheet, src, dst, {0, 0}, 0.0f, WHITE);

        if (showHitbox) {
            DrawCircleLines(static_cast<int>(pool.x[i]), static_cast<int>(pool.y[i]), pool.radius[i], WHITE);
        }
    }
}