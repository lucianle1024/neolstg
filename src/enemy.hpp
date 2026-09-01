//
// Created by lucianle1024 on 25/8/26.
//

#ifndef NEOLSTG_ENEMY_HPP
#define NEOLSTG_ENEMY_HPP
#include <raylib.h>
#include <vector>
#include <cmath>

// Templates (Shared Data)
enum class EnemyType {
    Placeholder,
    Entity1,
};

struct EnemyTemplateInfo {
    // Sprite Data
    float srcX, srcY, frameW, frameH, frameGap;

    // Animation Data
    int maxFrames;
    float animSpeed;

    // Base Stats
    int maxHealth;
    float hitboxRadius;
    int scoreValue;

    // Shooting Data
    float shootInterval;
    float bulletSpeed;
};

// Enemy database
const EnemyTemplateInfo EnemyTemplateTable[] {
    // srcX, srcY, frameW, frameH, frameGap, maxFrames, animSpeed, maxHealth, hitboxRadius, scoreValue

    // 0. Placeholder
    { 0.0f,  0.0f,  0.0f, 0.0f, 0.0f, 0, 0.0f, 0, 0.0f, 0, 0.0f, 0.0f  },

    // 1. Entity1
    {12.0f,
        6.0f,
        32.0f,
        32.0f,
        4.0f,
        3,
        0.5f,
        5,
        8.0f,
        100,
        1.5f,
        200.0f},
};

// Instances (Unique data per enemy)
static int nextEnemyID = 1;
struct Enemy {
    int id = 0;

    EnemyType type = EnemyType::Placeholder;

    float x = 0.0f;
    float y = 0.0f;
    float vx = 0.0f;
    float vy = 0.0f;

    int currentHealth = 1;
    bool alive = true;
    float flashTimer = 0.0f;
    int spriteFrame = 0;
    float animTimer = 0.0f;
    float shootTimer = 0.0f;
};

inline int spawnEnemy(std::vector<Enemy>& enemies, EnemyType type, float x, float y, float vx, float vy) {
    Enemy e;
    e.id = nextEnemyID++;
    e.type = type;
    e.x = x;
    e.y = y;
    e.vx = vx;
    e.vy = vy;

    // Look up max health from the template database
    e.currentHealth = EnemyTemplateTable[static_cast<int>(type)].maxHealth;

    enemies.push_back(e);

    return e.id;
}

inline void updateEnemy(std::vector<Enemy>& enemies, float dt, float canvasW, float canvasH,
                        BulletPool& enemyBullets, const Player& player) {
    for (int i = static_cast<int>(enemies.size()) - 1; i >= 0; --i) {
        auto& e = enemies[i];
        const auto& info = EnemyTemplateTable[static_cast<int>(e.type)];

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

        // Shooting logic (Temporary, will refactor later)
        // e.shootTimer += dt;
        // if (e.shootTimer >= info.shootInterval) {
        //     e.shootTimer = 0.0f;
        //
        //     // Calculate angle to player
        //     float dx = player.x - e.x;
        //     float dy = player.y - e.y;
        //     float angle = std::atan2(dy, dx);
        //
        //     // Calculate velocity based on angle
        //     float bvx = std::cos(angle) * info.bulletSpeed;
        //     float bvy = std::sin(angle) * info.bulletSpeed;
        //
        //     // Spawn the bullet
        //     enemyBullets.spawn(e.x, e.y, bvx, bvy, 4.0f, 0, 0);
        // }

        // Despawn if enemy is way off screen or dead
        if (e.x < -100.0f || e.x > canvasW + 100.0f ||
            e.y < -100.0f || e.y > canvasH + 100.0f ||
            !e.alive) {
            enemies.erase(enemies.begin() + i);
        }
    }
}

inline void drawEnemy(const std::vector<Enemy>& enemies, Texture2D& sheet, Texture2D& flash, bool showHitbox = false) {
    for (const auto& e : enemies) {

        // Grab the static stats for this specific enemy type
        const auto& info = EnemyTemplateTable[static_cast<int>(e.type)];

        Rectangle src = {
            info.srcX + static_cast<float>(e.spriteFrame) * (info.frameW + info.frameGap),
            info.srcY,
            info.frameW,
            info.frameH,
        };

        Rectangle dst = {
            e.x - info.frameW / 2.0f,
            e.y - info.frameH / 2.0f,
            info.frameW,
            info.frameH,
        };

        DrawTexturePro(sheet, src, dst, {0, 0}, 0.0f, WHITE);

        // Flash if hit
        if (e.flashTimer > 0.0f) {
            DrawTexturePro(flash, src, dst, {0, 0}, 0.0f, WHITE);
        }
        else {
            DrawTexturePro(sheet, src, dst, {0, 0}, 0.0f, WHITE);
        }

        if (showHitbox) {
            DrawCircleLines(static_cast<int>(e.x), static_cast<int>(e.y), info.hitboxRadius, GREEN);
        }
    }
}

#endif //NEOLSTG_ENEMY_HPP
