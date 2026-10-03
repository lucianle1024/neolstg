//
// Created by lucianle1024 on 5/9/26.
//

#include "hud.h"
#include "config.h"
#include "sol/usertype_core.hpp"

static const float powerLabelW = 32.0f;
static const float scoreLabelW = 37.0f;
static const float scoreValueFrame = 16.0f;

static const HUDTemplateInfo hudTable[] {
    // 0. Placeholder
    {},

    // 1. Score
    {.srcX = 112.0f, .srcY = 208.0f, .frameW = scoreLabelW, .frameH = 16.0f},

    // 2. Bomb
    {.srcX = 0.0f, .srcY = 226.0f, .frameW = 31.0f, .frameH = 13.0f},

    // 3. Live
    {.srcX = 32.0f, .srcY = 226.0f, .frameW = 32.0f, .frameH = 14.0f},

    // 4. BombStock
    {.srcX = 48.0f, .srcY = 209.0f, .frameW = 15.0f, .frameH = 15.0f},

    // 5. LiveStock
    {.srcX = 146.0f, .srcY = 192.0f, .frameW = 14.0f, .frameH = 16.0f},

    // 6. Power
    {.srcX = 64.0f, .srcY = 226.0f, .frameW = powerLabelW, .frameH = 13.0f},

    // 7. NumberZero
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

void DrawHUD(const Player& p, Texture2D& sheet) {
    float labelX = Config::AREA_OFFSET_X + Config::AREA_W + 80.0f;
    float lineBreakY = 80.0f;
    float spacingY = 24.0f;

    // Score
    DrawHUDElement(sheet, HUDType::Score, labelX, lineBreakY, YELLOW);
    lineBreakY += spacingY;
    
    float scoreLabelCenterX = labelX + scoreLabelW / 2.0f;
    float scoreValueW = scoreValueFrame * 8.0f; // 8 digits
    float scoreValueStartX = scoreLabelCenterX - scoreValueW / 2.0f;

    DrawSpriteScore(sheet, p.score, scoreValueStartX, lineBreakY);

    lineBreakY += spacingY + 100.0f;

    float bpLabelX = scoreValueStartX;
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
    DrawHUDElement(sheet, HUDType::Power, labelX, lineBreakY, YELLOW);

    int maxPower = 60; // temporary value
    float powerBarW = 128.0f;
    float powerBarH = 8.0f;
    float powerLabelCenterX = labelX + powerLabelW / 2.0f;
    int powerBarStartX = static_cast<int>(powerLabelCenterX - (powerBarW / 2));
    int powerBarOffsetY = 20;
    float powerFill = std::min(
        static_cast<float>(p.power) / static_cast<float>(maxPower), 1.0f
    );

    // Power bar outline
    DrawRectangle(
        powerBarStartX,
        static_cast<int>(lineBreakY) + powerBarOffsetY,
        static_cast<int>(powerBarW),
        static_cast<int>(powerBarH),
        MAROON
    );

    // Power bar fill
    DrawRectangle(
        powerBarStartX,
        static_cast<int>(lineBreakY) + powerBarOffsetY,
        static_cast<int>(powerBarW * powerFill),
        static_cast<int>(powerBarH),
        GREEN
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