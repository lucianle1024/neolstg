//
// Created by lucianle1024 on 25/8/26.
//

#ifndef NEOLSTG_PLAYER_HPP
#define NEOLSTG_PLAYER_HPP
#include <raylib.h>
#include <algorithm>
#include "bullets.hpp"

struct Player {
    float x = 320.0f;
    float y = 400.0f;
    float hitboxRadius = 4.0f;
    float spriteFrame = 0.0f;
    float shootCooldown = 0.0f;
    int power = 20;
    int lives = 3;
    int bombs = 3;
    int score = 0;
    bool invincible = false;
    float invincibleTimer = 0.0f;
    float deathTimer = 0.0f;
};

inline void respawnPlayer(Player& p, float canvasW, float canvasH ) {
    // Reset player position after death
    p.x = canvasW / 2.0f;
    p.y = canvasH - 80.0f;

    // Lose some power
    p.power = std::max(0, p.power - 5);

    // Invincibility window
    p.invincible = true;
    p.invincibleTimer = 2.0f;
}

inline void updatePlayer(Player& p, float dt, float canvasWidth, float canvasHeight) {
    constexpr float defaultSpeed = 300.0f;
    constexpr float focusSpeed = 150.0f;
    constexpr float frameWidth = 32.0f;
    constexpr float frameHeight = 48.0f;

    if (p.deathTimer > 0.0f) {
        p.deathTimer -= dt;
        if (p.deathTimer <= 0.0f) {
            respawnPlayer(p, canvasWidth, canvasHeight);
        }
        return;
    }

    float dynamicSpeed = IsKeyDown(KEY_LEFT_SHIFT) ? focusSpeed : defaultSpeed;

    if (IsKeyDown(KEY_RIGHT)) {
        p.x += dynamicSpeed * dt;
        p.spriteFrame = 3;
    }
    else if (IsKeyDown(KEY_LEFT)) {
        p.x -= dynamicSpeed * dt;
        p.spriteFrame = 2;
    }
    else {
        p.spriteFrame = 0;
    }

    if (IsKeyDown(KEY_UP)) {
        p.y -= dynamicSpeed * dt;
    }
    if (IsKeyDown(KEY_DOWN)) {
        p.y += dynamicSpeed * dt;
    }

    p.x = std::clamp(p.x, frameWidth / 2.0f, canvasWidth - frameWidth / 2.0f);
    p.y = std::clamp(p.y, frameHeight / 2.0f, canvasHeight - frameHeight / 2.0f);

    if (p.shootCooldown > 0.0f) {
        p.shootCooldown -= dt;
    }

    if (p.invincible) {
        p.invincibleTimer -= dt;
        if (p.invincibleTimer < 0.0f) {
            p.invincible = false;
        }
    }
}

inline void drawPlayer(const Player& p, Texture2D& sheet, bool showHitbox = false) {
    constexpr float frameWidth = 32.0f;
    constexpr float frameHeight = 48.0f;

    if (p.deathTimer > 0.0f) return;

    Rectangle src = {p.spriteFrame * frameWidth, 0, frameWidth, frameHeight};
    Rectangle dst = {p.x - frameWidth / 2.0f, p.y - frameHeight / 2.0f, frameWidth, frameHeight};
    DrawTexturePro(sheet, src, dst, {0, 0}, 0.0f, WHITE);
    if (showHitbox) {
        DrawCircleLines(static_cast<int>(p.x), static_cast<int>(p.y), p.hitboxRadius, GREEN);
    }
}

inline void playerShoot(const Player& p, BulletPool& pool) {
    constexpr float speed = -900.0f;
    constexpr float radius = 4.0f;
    constexpr int frame = 0;

    if (p.power < 20) {
        pool.spawn(p.x, p.y - 20.0f, 0.0f, speed, radius, frame);
    }
    else if (p.power < 30) {
        pool.spawn(p.x - 10.0f, p.y - 20.0f, 0.0f, speed, radius, frame);
        pool.spawn(p.x + 10.0f, p.y - 20.0f, 0.0f, speed, radius, frame);
    }
}

#endif //NEOLSTG_PLAYER_HPP
