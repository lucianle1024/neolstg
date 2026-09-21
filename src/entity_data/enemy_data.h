//
// Created by lucianle1024 on 20/9/26.
//

#ifndef NEOLSTG_ENEMY_DATA_H
#define NEOLSTG_ENEMY_DATA_H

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
    int maxHP;
    float hitboxR;
    int scoreValue;
};

// Instances (Unique data per enemy)
struct Enemy {
    int id = 0;

    EnemyType type = EnemyType::Placeholder;

    float x = 0.0f;
    float y = 0.0f;
    float vx = 0.0f;
    float vy = 0.0f;

    int currentHP = 1;
    bool alive = true;
    float flashTimer = 0.0f;
    int spriteFrame = 0;
    float animTimer = 0.0f;
    float shootTimer = 0.0f;
};

struct EnemyPool {
    static constexpr int MAX = 512;
    Enemy enemies[MAX];
    int count = 0;
};

#endif //NEOLSTG_ENEMY_DATA_H
