//
// Created by lucianle1024 on 20/9/26.
//

#ifndef NEOLSTG_PLAYER_DATA_H
#define NEOLSTG_PLAYER_DATA_H

#include <string>
#include "../entity_data/shot_data.h"

enum class PlayerType {
    Placeholder,
    Player1,
};

struct PlayerTemplateInfo {
    std::string spriteName;
    float frameW, frameH, hitboxR, collectR, moveSpeed, focusSpeed;
    float srcX, srcY;
};

struct Player {
    PlayerType type = PlayerType::Placeholder;

    float x = 0.0f;
    float y = 0.0f;

    int power = 0;
    int lives = 0;
    int bombs = 0;
    int score = 0;
    int displayedScore = 0;
    float scoreDisplayTimer = 0.0f;

    ShotType shotType = ShotType::Placeholder;
    Shot option[2];
    int activeOption = 0;

    float spriteFrame = 0.0f;

    float shootCooldown = 0.0f;
    float optionCooldown = 0.0f;

    bool invincible = false;
    float invTimer = 0.0f;
    float deathTimer = 0.0f;

    bool respawning = false;
};

#endif //NEOLSTG_PLAYER_DATA_H
