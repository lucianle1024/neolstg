//
// Created by lucianle1024 on 3/9/26.
//

#include "bullets.h"
#include <cmath>

static const BulletSpriteInfo playerBulletTable[] = {
    // 0. Player shot
    {
        .srcX = 67,
        .srcY = 25,
        .frameW = 12,
        .frameH = 13,
        .hitboxR = 3.0f,
        .damage = 1
    },

    // 1. Forward shot
    {
        .srcX = 64,
        .srcY = 48,
        .frameW = 16,
        .frameH = 16,
        .hitboxR = 4.0f,
        .damage = 2
    }
};

static const BulletSpriteInfo enemyBulletTable[] = {
    {
        .srcX = 0,
        .srcY = 96,
        .frameW = 16, 
        .frameH = 16,
        .hitboxR = 4.0f,
        .damage = 1
    },

    {
        .srcX = 0,
        .srcY = 48,
        .frameW = 16,
        .frameH = 16,
        .hitboxR = 4.0f,
        .damage = 1
    },
};

const BulletSpriteInfo& GetPlayerBulletSprite(int type) {
    return playerBulletTable[type];
}

const BulletSpriteInfo& GetEnemyBulletSprite(int type) {
    return enemyBulletTable[type];
}

void SpawnBullets(
    BulletPool& pool,
    float x, float y,
    float vx, float vy,
    int frame,
    int type
) {
    if (pool.count >= BulletPool::MAX) return;

    const auto& bulletProps = (pool.owner == BulletOwner::Enemy)
        ? GetEnemyBulletSprite(type)
        : GetPlayerBulletSprite(type);

    pool.x[pool.count] = x;
    pool.y[pool.count] = y;
    pool.vx[pool.count] = vx;
    pool.vy[pool.count] = vy;
    pool.radius[pool.count] = bulletProps.hitboxR;
    pool.frame[pool.count] = frame;
    pool.type[pool.count] = type;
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

void UpdateBullets(BulletPool& pool, float dt, float areaW, float areaH) {
    for (int i = pool.count - 1; i >= 0; i--) {
        pool.x[i] += pool.vx[i] * dt;
        pool.y[i] += pool.vy[i] * dt;

        if (pool.x[i] < -50.0f || pool.x[i] > areaW + 50.0f ||
            pool.y[i] < -50.0f || pool.y[i] > areaH + 50.0f) {
            RemoveBullets(pool, i);
        }
    }
}

void DrawBullets(const BulletPool& pool, Texture2D& sheet, BulletOwner owner) {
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
            .x = pool.x[i],
            .y = pool.y[i],
            .width = bulletProps.frameW,
            .height = bulletProps.frameH
        };

        Vector2 origin = {
            bulletProps.frameW / 2.0f,
            bulletProps.frameH / 2.0f
        };

        float rotation = 0.0f;
        if (pool.vx[i] != 0.0f || pool.vy[i] != 0.0f) {
            rotation = std::atan2(pool.vy[i], pool.vx[i]) * RAD2DEG + 90.0f;
        }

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