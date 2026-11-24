//
// Created by lucianle1024 on 4/9/26.
//

#include <raylib.h>
#include <algorithm>
#include "player.h"
#include "shot.h"
#include "../systems/config.h"

static const PlayerTemplateInfo playerTable[] {
    // 0. Player0
    {},

    // 1. Player1
    { 
        .spriteName = "player_sprite", 
        .frameW = 32.0f, 
        .frameH = 48.0f, 
        .hitboxR = 4.0f,
        .collectR = 12.0f,
        .moveSpeed = 300.0f, 
        .focusSpeed = 150.0f
    }
};

const PlayerTemplateInfo& GetPlayerTemplate(int index) {
    return playerTable[index];
}

void RespawnPlayer(Player& p, float canvasW, float canvasH) {
    // Reset player position after death
    p.x = canvasW / 2.0f;
    p.y = canvasH + 32.0f;

    // Lose some power
    p.power = std::max(0, p.power - 5);

    // Invincibility window
    p.invincible = true;
    p.invTimer = 2.0f;

    p.respawning = true;
}

void UpdatePlayer(
    Player& p,
    BulletPool& playerBulletPool,
    float dt,
    float canvasW,
    float canvasH,
    Assets& assets
) {
    const auto& info = GetPlayerTemplate(static_cast<int>(p.type));

    if (p.deathTimer > 0.0f) {
        p.deathTimer -= dt;
        if (p.deathTimer <= 0.0f) {
            RespawnPlayer(p, canvasW, canvasH);

        }
        return;
    }

    constexpr float vy = -120.0f;

    if (p.respawning) {
        p.y += vy * dt;

        if (p.y <= Config::PLAYER_SPAWN_Y) {
            p.y = Config::PLAYER_SPAWN_Y;
            p.respawning = false;
        }

        return;
    }

    float dynamicSpeed = IsKeyDown(KEY_LEFT_SHIFT) ? info.focusSpeed : info.moveSpeed;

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

    if (IsKeyDown(KEY_Z) && !p.respawning) {
        if (p.shootCooldown <= 0.0f) {
            p.shootCooldown = 0.08f;
            ExecuteMainShoot(p, playerBulletPool);
            assets.PlaySFX("player_shoot");
        }

        if (p.optionCooldown <= 0.0f) {
            p.optionCooldown = GetShotTemplate(p.shotType).fireRate;
            ExecuteOptionShoot(p, playerBulletPool);
        }
    }

    if (p.shootCooldown > 0.0f) {
        p.shootCooldown -= dt;
    }

    if (p.optionCooldown > 0.0f) {
        p.optionCooldown -= dt;
    }

    if (p.invincible) {
        p.invTimer -= dt;
        if (p.invTimer < 0.0f) {
            p.invincible = false;
        }
    }

    p.x = std::clamp(p.x, info.frameW / 2.0f, canvasW - info.frameW / 2.0f);
    p.y = std::clamp(p.y, info.frameH / 2.0f, canvasH - info.frameH / 2.0f);
}

void DrawPlayer(const Player& p, Texture2D& sheet) {
    if (p.deathTimer > 0.0f) return;
    const auto& playerProps = GetPlayerTemplate(static_cast<int>(p.type));
    
    Rectangle src = {
        .x = p.spriteFrame * playerProps.frameW, 
        .y = 0, 
        .width = playerProps.frameW, 
        .height = playerProps.frameH
    };
    
    Rectangle dst = {
        .x = p.x - playerProps.frameW / 2.0f, 
        .y = p.y - playerProps.frameH / 2.0f, 
        .width = playerProps.frameW, 
        .height = playerProps.frameH
    };
    
    DrawTexturePro(sheet, src, dst, {0, 0}, 0.0f, WHITE);
}

void DrawPlayerHitbox(const Player &p) {
    const auto& playerProps = GetPlayerTemplate(static_cast<int>(p.type));

    DrawCircleLines(
        static_cast<int>(p.x),
        static_cast<int>(p.y),
        playerProps.hitboxR,
        GREEN
    );

    DrawCircleLines(
        static_cast<int>(p.x),
        static_cast<int>(p.y),
        playerProps.collectR,
        BLUE
    );
}
