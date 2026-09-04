//
// Created by lucianle1024 on 3/9/26.
//

#include "Enemy.hpp"
#include "Player.cpp"

void UpdateEnemy(EnemyPool& pool, float delta_t, float canvas_w, float canvas_h) {
    for (int i = pool.count - 1; i >= 0; i--) {
        auto& e = pool.enemies[i];
        const auto& info = EnemyTemplateTable[static_cast<int>(e.type)];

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
        const auto& info = EnemyTemplateTable[static_cast<int>(e.type)];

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

        DrawTexturePro(sheet, src, dst, {0, 0}, 0.0f, WHITE);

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