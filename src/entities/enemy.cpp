//
// Created by lucianle1024 on 3/9/26.
//

#include "enemy.h"

static const EnemyTemplateInfo enemyTable[] {
    // 0. Placeholder
{},

    // 1. Entity1
{
        .srcX = 12.0f,
        .srcY = 6.0f,
        .frameW = 32.0f,
        .frameH = 32.0f,
        .frameGap = 4.0f,
        .maxFrames = 3,
        .animSpeed = 0.5f,
        .maxHP = 5,
        .hitboxR = 8.0f,
        .scoreValue = 100,
    },
};

const EnemyTemplateInfo& GetEnemyTemplate(int index) {
    return enemyTable[index];
}

static int nextEnemyID = 1;

void ResetEnemyID() {
    nextEnemyID = 1;
}
int SpawnEnemy(
    EnemyPool& pool,
    EnemyType type,
    int hpOverride, 
    float x, float y,
    float vx, float vy
) {
    if (pool.count >= EnemyPool::MAX) return - 1;

    pool.enemies[pool.count] = Enemy();

    pool.enemies[pool.count].id = nextEnemyID++;
    pool.enemies[pool.count].type = type;
    pool.enemies[pool.count].x = x;
    pool.enemies[pool.count].y = y;
    pool.enemies[pool.count].vx = vx;
    pool.enemies[pool.count].vy = vy;

    // Look up max health from the template database
    if (hpOverride > 0) {
        pool.enemies[pool.count].currentHP = hpOverride;
    }
    else {
        const auto& enemyInTable = GetEnemyTemplate(static_cast<int>(type));
        pool.enemies[pool.count].currentHP = enemyInTable.maxHP;
    }

    pool.count++;
    return pool.enemies[pool.count - 1].id;
}

void RemoveEnemy(EnemyPool& pool, int i) {
    pool.count--;
    pool.enemies[i] = pool.enemies[pool.count];
}

void UpdateEnemy(EnemyPool& pool, float dt, float areaW, float areaH) {
    for (int i = pool.count - 1; i >= 0; i--) {
        auto& e = pool.enemies[i];
        const auto& info = GetEnemyTemplate(static_cast<int>(e.type));

        // Enemy movement
        e.x += e.vx * dt;
        e.y += e.vy * dt;

        if (e.flashTimer > 0.0f) {
            e.flashTimer -= dt;
        }

        // Sprite animation
        e.animTimer += dt;
        if (e.animTimer >= info.animSpeed) {
            e.animTimer = 0.0f;
            e.spriteFrame++;
            if (e.spriteFrame > info.maxFrames) {
                e.spriteFrame = 0;
            }
        }

        // Despawn if enemy is way off screen or dead
        if (e.x < -100.0f || e.x > areaW + 100.0f ||
            e.y < -100.0f || e.y > areaH + 100.0f ||
            !e.alive) {
            RemoveEnemy(pool, i);
        }
    }
}

void DrawEnemy(EnemyPool& pool, Texture2D& sheet, Texture2D& flash) {
    for (int i = 0; i < pool.count; i++) {

        // Grab the static stats for this specific enemy type
        const auto& e = pool.enemies[i];
        const auto& enemyProps = GetEnemyTemplate(static_cast<int>(e.type));

        Rectangle src = {
            .x = enemyProps.srcX + static_cast<float>(e.spriteFrame) * (enemyProps.frameW + enemyProps.frameGap),
            .y = enemyProps.srcY,
            .width = enemyProps.frameW,
            .height = enemyProps.frameH,
        };

        Rectangle dst = {
            .x = e.x - enemyProps.frameW / 2.0f,
            .y = e.y - enemyProps.frameH / 2.0f,
            .width = enemyProps.frameW,
            .height = enemyProps.frameH,
        };

        //DrawTexturePro(sheet, src, dst, {0, 0}, 0.0f, WHITE);

        // Flash if hit
        if (e.flashTimer > 0.0f) {
            DrawTexturePro(flash, src, dst, {0, 0}, 0.0f, WHITE);
        }
        else {
            DrawTexturePro(sheet, src, dst, {0, 0}, 0.0f, WHITE);
        }
    }
}

void DrawEnemyHitbox(const EnemyPool& pool) {
    for (int i = 0; i < pool.count; i++) {
        const auto& e = pool.enemies[i];
        const auto& enemyProps = GetEnemyTemplate(static_cast<int>(e.type));

        DrawCircleLines(
            static_cast<int>(e.x),
            static_cast<int>(e.y),
            enemyProps.hitboxR,
            GREEN
        );
    }
}