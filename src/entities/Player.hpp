//
// Created by lucianle1024 on 25/8/26.
//

#ifndef NEOLSTG_PLAYER_HPP
#define NEOLSTG_PLAYER_HPP
#include <raylib.h>
#include <string>
#include "Bullets.hpp"

enum class PlayerType {
    Placeholder,
    Player1,
};

struct PlayerTemplateInfo {
    std::string sprite_name;
    float frame_w;
    float frame_h;
    float hitbox_r;
    float move_speed;
    float focus_speed;
};

const PlayerTemplateInfo PlayerTemplateTable[] = {
    // 0. Player0
    {"none", 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},

    // 1. Player1
    { "player_sprite", 32.0f, 48.0f, 2.0f, 300.0f, 150.0f}
};

struct Player {
    PlayerType type = PlayerType::Placeholder;

    float x = 0.0f;
    float y = 0.0f;
    int power = 0;
    int lives = 0;
    int bombs = 0;
    int score = 0;
    float sprite_frame = 0.0f;
    float shoot_cooldown = 0.0f;
    bool invincible = false;
    float inv_timer = 0.0f;
    float death_timer = 0.0f;
};

void RespawnPlayer(Player& p, float canvas_w, float canvas_h );

void UpdatePlayer(Player& p, BulletPool& player_bullet_pool, float delta_t, float canvas_w, float canvas_h);

void DrawPlayer(const Player& p, Texture2D& sheet, bool show_hitbox);

void PlayerShoot(const Player& p, BulletPool& pool);

#endif //NEOLSTG_PLAYER_HPP
