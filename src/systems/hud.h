//
// Created by lucianle1024 on 28/8/26.
//

#ifndef NEOLSTG_HUD_H
#define NEOLSTG_HUD_H

#include "raylib.h"
#include "../entities/player.h"

enum class HUDType {
    Placeholder,
    HiScore,
    Score,
    Bomb,
    Live,
    BombStock,
    LiveStock,
    Power,
    NumberZero
};

struct HUDTemplateInfo {
    float srcX, srcY, frameW, frameH;
};

const HUDTemplateInfo& GetHUDTemplate(int index);
void DrawHUDElement(Texture2D& sheet, HUDType type, float x, float y, Color color);
void DrawSpriteScore(Texture2D& sheet, int score, float startX, float startY);
void DrawHUD(const Player& p, Texture2D& sheet, int highScore);
void AlwaysDrawHUD(Font customFont);

#endif //NEOLSTG_HUD_H
