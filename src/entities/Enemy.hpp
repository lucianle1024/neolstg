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

// Enemy database
const EnemyTemplateInfo EnemyTemplateTable[] {
    // src_x, src_y, frame_w, frame_h, frame_gap, max_frames, anim_speed, max_health, hitbox_r, score_value

    // 0. Placeholder
    { 0.0f,  0.0f,  0.0f, 0.0f, 0.0f, 0, 0.0f, 0, 0.0f, 0 },

    // 1. Entity1
{
    12.0f,
    6.0f,
    32.0f,
    32.0f,
    4.0f,
    3,
    0.5f,
    5,
    8.0f,
    100,
    },
};

// Instances (Unique data per enemy)
static int next_enemy_id = 1;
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

struct EnemyPool {
    static constexpr int MAX = 512;
    Enemy enemies[MAX];
    int count = 0;

    void RemoveEnemy(int i) {
        count--;
        enemies[i] = enemies[count];
    }

    int SpawnEnemy(EnemyType type, int hp_override, float x, float y, float vx, float vy) {
        if (count >= MAX) return - 1;

        enemies[count] = Enemy();

        enemies[count].id = next_enemy_id++;
        enemies[count].type = type;
        enemies[count].x = x;
        enemies[count].y = y;
        enemies[count].vx = vx;
        enemies[count].vy = vy;

        // Look up max health from the template database
        if (hp_override > 0) {
            enemies[count].current_hp = hp_override;
        }
        else {
            enemies[count].current_hp = EnemyTemplateTable[static_cast<int>(type)].max_hp;
        }

        count++;
        return enemies[count - 1].id;
    }
};

void UpdateEnemy(EnemyPool& pool, float delta_t, float canvas_w, float canvas_h);

void DrawEnemy(EnemyPool& pool, Texture2D& sheet, Texture2D& flash, bool show_hitbox);

#endif //NEOLSTG_ENEMY_HPP
