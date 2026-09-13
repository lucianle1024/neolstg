//
// Created by lucianle1024 on 4/9/26.
//

#include <raylib.h>
#include <algorithm>
#include "Player.hpp"
#include "../systems/Config.hpp"

static const PlayerTemplateInfo player_array[] {
    // 0. Player0
    {},

    // 1. Player1
    { "player_sprite", 32.0f, 48.0f, 2.0f, 300.0f, 150.0f}
};

const PlayerTemplateInfo& GetPlayerTemplate(int index) {
    return player_array[index];
}

void RespawnPlayer(Player& p, float canvas_w, float canvas_h) {
    // Reset player position after death
    p.x = canvas_w / 2.0f;
    p.y = canvas_h;

    // Lose some power
    p.power = std::max(0, p.power - 5);

    // Invincibility window
    p.invincible = true;
    p.inv_timer = 2.0f;

    p.respawning = true;
}

void UpdatePlayer(Player& p, BulletPool& player_bullet_pool, float delta_t, float canvas_w, float canvas_h) {
    const auto& info = GetPlayerTemplate(static_cast<int>(p.type));

    if (p.death_timer > 0.0f) {
        p.death_timer -= delta_t;
        if (p.death_timer <= 0.0f) {
            RespawnPlayer(p, canvas_w, canvas_h);

        }
        return;
    }

    constexpr float vy = -300.0f;

    if (p.respawning) {
        p.y += vy * delta_t;

        if (p.y <= Config::player_spawn_y) {
            p.y = Config::player_spawn_y;
            p.respawning = false;
        }

        return;
    }

    float dynamic_speed = IsKeyDown(KEY_LEFT_SHIFT) ? info.focus_speed : info.move_speed;

    if (IsKeyDown(KEY_RIGHT)) {
        p.x += dynamic_speed * delta_t;
        p.sprite_frame = 3;
    }
    else if (IsKeyDown(KEY_LEFT)) {
        p.x -= dynamic_speed * delta_t;
        p.sprite_frame = 2;
    }
    else {
        p.sprite_frame = 0;
    }

    if (IsKeyDown(KEY_UP)) {
        p.y -= dynamic_speed * delta_t;
    }
    if (IsKeyDown(KEY_DOWN)) {
        p.y += dynamic_speed * delta_t;
    }

    if (IsKeyDown(KEY_Z) && p.shoot_cooldown <= 0.0f) {
        p.shoot_cooldown = 0.08f;
        PlayerShoot(p, player_bullet_pool);
    }

    if (p.shoot_cooldown > 0.0f) {
        p.shoot_cooldown -= delta_t;
    }

    if (p.invincible) {
        p.inv_timer -= delta_t;
        if (p.inv_timer < 0.0f) {
            p.invincible = false;
        }
    }

    p.x = std::clamp(p.x, info.frame_w / 2.0f, canvas_w - info.frame_w / 2.0f);
    p.y = std::clamp(p.y, info.frame_h / 2.0f, canvas_h - info.frame_h / 2.0f);
}

void DrawPlayer(const Player& p, Texture2D& sheet, bool show_hitbox = false) {
    if (p.death_timer > 0.0f) return;

    const auto& info = GetPlayerTemplate(static_cast<int>(p.type));
    Rectangle src = {p.sprite_frame * info.frame_w, 0, info.frame_w, info.frame_h};
    Rectangle dst = {p.x - info.frame_w / 2.0f, p.y - info.frame_h / 2.0f, info.frame_w, info.frame_h};
    DrawTexturePro(sheet, src, dst, {0, 0}, 0.0f, WHITE);
    
    if (show_hitbox) {
        DrawCircleLines(static_cast<int>(p.x), static_cast<int>(p.y), info.hitbox_r, GREEN);
    }
}

void PlayerShoot(const Player& p, BulletPool& pool) {
    constexpr float speed = -900.0f;
    constexpr float radius = 4.0f;
    constexpr int frame = 0;

    if (p.power < 20) {
        pool.SpawnBullets(p.x, p.y - 20.0f, 0.0f, speed, radius, frame);
    }
    else if (p.power < 30) {
        pool.SpawnBullets(p.x - 10.0f, p.y - 20.0f, 0.0f, speed, radius, frame);
        pool.SpawnBullets(p.x + 10.0f, p.y - 20.0f, 0.0f, speed, radius, frame);
    }
}