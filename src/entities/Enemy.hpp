//
// Created by lucianle1024 on 25/8/26.
//

#ifndef NEOLSTG_ENEMY_HPP
#define NEOLSTG_ENEMY_HPP
#include <raylib.h>

// Templates (Shared Data)
enum class EnemyType {
    Placeholder,
    Entity1,
};

struct EnemyTemplateInfo {
    // Sprite Data
    float src_x, src_y, frame_w, frame_h, frame_gap;

    // Animation Data
    int max_frames;
    float anim_speed;

    // Base Stats
    int max_hp;
    float hitbox_r;
    int score_value;
};

// Instances (Unique data per enemy)
struct Enemy {
    int id = 0;

    EnemyType type = EnemyType::Placeholder;

    float x = 0.0f;
    float y = 0.0f;
    float vx = 0.0f;
    float vy = 0.0f;

    int current_hp = 1;
    bool alive = true;
    float flash_timer = 0.0f;
    int sprite_frame = 0;
    float anim_timer = 0.0f;
    float shoot_timer = 0.0f;
};

const EnemyTemplateInfo& GetEnemyTemplate(int index);

struct EnemyPool {
    static constexpr int MAX = 512;
    Enemy enemies[MAX];
    int count = 0;

    void RemoveEnemy(int i) {
        count--;
        enemies[i] = enemies[count];
    }

    int SpawnEnemy(EnemyType type, int hp_override, float x, float y, float vx, float vy);
};

void UpdateEnemy(EnemyPool& pool, float delta_t, float canvas_w, float canvas_h);

void DrawEnemy(EnemyPool& pool, Texture2D& sheet, Texture2D& flash, bool show_hitbox);

#endif //NEOLSTG_ENEMY_HPP
