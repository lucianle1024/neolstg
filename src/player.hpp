//
// Created by lucianle1024 on 25/8/26.
//

#ifndef NEOLSTG_PLAYER_HPP
#define NEOLSTG_PLAYER_HPP
#include <raylib.h>
#include <algorithm>

struct Player {
    float x = 320.0f;
    float y = 400.0f;
    float hitboxRadius = 4.0f;
    float spriteFrame = 0.0f;
    float shootCooldown = 0.0f;
    int power = 0;
    int lives = 3;
    int bombs = 3;
    bool invincible = false;
    float invincibleTimer = 0.0f;
};

inline void updatePlayer(Player& p, float dt, float canvasWidth, float canvasHeight) {
    constexpr float defaultSpeed = 300.0f;
    constexpr float focusSpeed = 150.0f;
    constexpr float frameWidth = 32.0f;
    constexpr float frameHeight = 48.0f;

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

    Rectangle src = {p.spriteFrame * frameWidth, 0, frameWidth, frameHeight};
    Rectangle dst = {p.x - frameWidth / 2.0f, p.y - frameHeight / 2.0f, frameWidth, frameHeight};
    DrawTexturePro(sheet, src, dst, {0, 0}, 0.0f, WHITE);
    if (showHitbox) {
        DrawCircleLines(static_cast<int>(p.x), static_cast<int>(p.y), p.hitboxRadius, GREEN);
    }
}
#endif //NEOLSTG_PLAYER_HPP
