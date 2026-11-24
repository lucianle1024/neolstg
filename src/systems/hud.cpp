//
// Created by lucianle1024 on 5/9/26.
//

#include "hud.h"
#include "config.h"
#include "sol/usertype_core.hpp"

static const float highScoreLabelW = 53.0f;
static const float powerLabelW = 32.0f;
static const float scoreLabelW = 37.0f;
static const float scoreValueFrame = 16.0f;

static const HUDTemplateInfo hudTable[] {
    // 0. Placeholder
    {},

    // 1. HiScore
    {.srcX = 96.0f, .srcY = 208.0f, .frameW = highScoreLabelW, .frameH = 16.0f},

    // 2. Score
    {.srcX = 112.0f, .srcY = 208.0f, .frameW = scoreLabelW, .frameH = 16.0f},

    // 3. Bomb
    {.srcX = 0.0f, .srcY = 226.0f, .frameW = 31.0f, .frameH = 13.0f},

    // 4. Live
    {.srcX = 32.0f, .srcY = 226.0f, .frameW = 32.0f, .frameH = 14.0f},

    // 5. BombStock
    {.srcX = 48.0f, .srcY = 209.0f, .frameW = 15.0f, .frameH = 15.0f},

    // 6. LiveStock
    {.srcX = 146.0f, .srcY = 192.0f, .frameW = 14.0f, .frameH = 16.0f},

    // 7. Power
    {.srcX = 64.0f, .srcY = 226.0f, .frameW = powerLabelW, .frameH = 13.0f},

    // 8. NumberZero
    {.srcX = 0.0f, .srcY = 160.0f, .frameW = scoreValueFrame, .frameH = scoreValueFrame}
};

const HUDTemplateInfo& GetHUDTemplate(int index) {
    return hudTable[index];
}

void DrawHUDElement(Texture2D& sheet, HUDType type, float x, float y, Color color) {
    const auto& info = GetHUDTemplate(static_cast<int>(type));

    Rectangle src = {
        .x = info.srcX,
        .y = info.srcY,
        .width = info.frameW,
        .height = info.frameH
    };

    Rectangle dst = {
        .x = x,
        .y = y,
        .width = info.frameW,
        .height = info.frameH
    };

    DrawTexturePro(sheet, src, dst, {0, 0}, 0.0f, color);
}

void DrawSpriteScore(Texture2D& sheet, int score, float startX, float startY) { 
    std::string scoreStr = TextFormat("%08d", score); 
    const auto& info = GetHUDTemplate(static_cast<int>(HUDType::NumberZero));   
    
    for (int i = 0; i < scoreStr.length(); i++) {
        int digit = scoreStr[i] - '0'; // Converts char '5' into int 5          
            
        Rectangle src = {
            .x = info.srcX + (static_cast<float>(digit) * info.frameW), // Shift X based on digit
            .y = info.srcY,
            .width = info.frameW,
            .height = info.frameH
        };
            
        Rectangle dst = {
            .x = startX + (static_cast<float>(i) * info.frameW),
            .y = startY,
            .width = info.frameW,
            .height = info.frameH
        };
            
        DrawTexturePro(sheet, src, dst, {0, 0}, 0.0f, WHITE);
    }
}

void DrawHUD(const Player& p, Texture2D& sheet, int highScore) {
    float columnCenterX = Config::AREA_OFFSET_X + Config::AREA_W + 100.0f;
    float lineBreakY = 50.0f;
    float spacingY = 24.0f;
    int scoreDigit = 8;
    float valueW = scoreValueFrame * static_cast<float>(scoreDigit);
    float valueStartX = columnCenterX - valueW / 2.0f;

    // HiScore
    float highScoreLabelX = columnCenterX - (highScoreLabelW / 2.0f);
    DrawHUDElement(sheet, HUDType::HiScore, highScoreLabelX, lineBreakY, YELLOW);
    lineBreakY += spacingY;

    DrawSpriteScore(sheet, highScore, valueStartX, lineBreakY);
    lineBreakY += spacingY;

    // Score
    float scoreLabelX = columnCenterX - (scoreLabelW / 2.0f);
    DrawHUDElement(sheet, HUDType::Score, scoreLabelX, lineBreakY, YELLOW);
    lineBreakY += spacingY;

    DrawSpriteScore(sheet, p.displayedScore, valueStartX, lineBreakY);
    lineBreakY += spacingY + 100.0f;

    float bpLabelX = valueStartX;
    float valueX = bpLabelX + 50.0f;

    // Bombs
    DrawHUDElement(sheet, HUDType::Bomb, bpLabelX, lineBreakY, YELLOW);
    for (int i = 0; i < p.bombs; i++) {
        float liveX = valueX + (static_cast<float>(i) * 16.0f);
        DrawHUDElement(sheet, HUDType::BombStock, liveX, lineBreakY, WHITE);
    }
    lineBreakY += spacingY;

    // Lives
    DrawHUDElement(sheet, HUDType::Live, bpLabelX, lineBreakY, YELLOW);
    for (int i = 0; i < p.lives; i++) {
        float liveX = valueX + (static_cast<float>(i) * 16.0f);
        DrawHUDElement(sheet, HUDType::LiveStock, liveX, lineBreakY, WHITE);
    }
    lineBreakY += spacingY + 20.0f;

    // Power
    float powerLabelX = columnCenterX - (powerLabelW / 2.0f);
    DrawHUDElement(sheet, HUDType::Power, powerLabelX, lineBreakY, YELLOW);

    // power value (quick debug)
    // DrawText(
    //     TextFormat("%d", p.power),
    //     static_cast<int>(powerLabelX + powerLabelW + 10.0f),
    //     static_cast<int>(lineBreakY),
    //     16,
    //     YELLOW
    // );

    float powerBarW = 128.0f;
    float powerBarH = 8.0f;
    int powerBarStartX = static_cast<int>(valueStartX);
    int powerBarOffsetY = 20;
    float powerFill = std::min(
        static_cast<float>(p.power) / static_cast<float>(Config::MAX_POWER), 1.0f
    );

    // Power bar outline
    DrawRectangle(
        powerBarStartX,
        static_cast<int>(lineBreakY) + powerBarOffsetY,
        static_cast<int>(powerBarW),
        static_cast<int>(powerBarH),
        BLACK
    );

    // Power bar fill
    DrawRectangle(
        powerBarStartX,
        static_cast<int>(lineBreakY) + powerBarOffsetY,
        static_cast<int>(powerBarW * powerFill),
        static_cast<int>(powerBarH),
        WHITE
    );

    lineBreakY += spacingY;
}

void AlwaysDrawHUD(Font customFont) {
    constexpr float fontSize = 16.0f;
    constexpr float spacing = 1.0f;
    constexpr Color tint = { 255, 255, 255, 255};

    // FPS
    DrawTextEx(customFont, TextFormat("%2ifps", GetFPS()), {590, 380}, fontSize, spacing, tint);
}