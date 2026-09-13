//
// Created by lucianle1024 on 3/9/26.
//

#include "Enemy.hpp"

static const EnemyTemplateInfo enemy_array[] {
    // src_x, src_y, frame_w, frame_h, frame_gap, max_frames, anim_speed, max_health, hitbox_r, score_value

    // 0. Placeholder
{},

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

const EnemyTemplateInfo& GetEnemyTemplate(int index) {
    return enemy_array[index];
}

static int next_enemy_id = 1;

int EnemyPool::SpawnEnemy(EnemyType type, int hp_override, float x, float y, float vx, float vy) {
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
        const auto& enemy_in_array = GetEnemyTemplate(static_cast<int>(type));
        enemies[count].current_hp = enemy_in_array.max_hp;
    }

    count++;
    return enemies[count - 1].id;
}

void UpdateEnemy(EnemyPool& pool, float delta_t, float canvas_w, float canvas_h) {
    for (int i = pool.count - 1; i >= 0; i--) {
        auto& e = pool.enemies[i];
        const auto& info = GetEnemyTemplate(static_cast<int>(e.type));

        // Enemy movement
        e.x += e.vx * delta_t;
        e.y += e.vy * delta_t;

        if (e.flash_timer > 0.0f) {
            e.flash_timer -= delta_t;
        }

        // Sprite animation
        e.anim_timer += delta_t;
        if (e.anim_timer >= info.anim_speed) {
            e.anim_timer = 0.0f;
            e.sprite_frame++;
            if (e.sprite_frame > info.max_frames) {
                e.sprite_frame = 0;
            }
        }

        // Despawn if enemy is way off screen or dead
        if (e.x < -100.0f || e.x > canvas_w + 100.0f ||
            e.y < -100.0f || e.y > canvas_h + 100.0f ||
            !e.alive) {
            pool.RemoveEnemy(i);
        }
    }
}

void DrawEnemy(EnemyPool& pool, Texture2D& sheet, Texture2D& flash, bool show_hitbox = false) {
    for (int i = 0; i < pool.count; i++) {

        // Grab the static stats for this specific enemy type
        const auto& e = pool.enemies[i];
        const auto& info = GetEnemyTemplate(static_cast<int>(e.type));

        Rectangle src = {
            info.src_x + static_cast<float>(e.sprite_frame) * (info.frame_w + info.frame_gap),
            info.src_y,
            info.frame_w,
            info.frame_h,
        };

        Rectangle dst = {
            e.x - info.frame_w / 2.0f,
            e.y - info.frame_h / 2.0f,
            info.frame_w,
            info.frame_h,
        };

        //DrawTexturePro(sheet, src, dst, {0, 0}, 0.0f, WHITE);

        // Flash if hit
        if (e.flash_timer > 0.0f) {
            DrawTexturePro(flash, src, dst, {0, 0}, 0.0f, WHITE);
        }
        else {
            DrawTexturePro(sheet, src, dst, {0, 0}, 0.0f, WHITE);
        }

        if (show_hitbox) {
            DrawCircleLines(static_cast<int>(e.x), static_cast<int>(e.y), info.hitbox_r, GREEN);
        }
    }
}