//
// Created by lucianle1024 on 5/9/26.
//

#include "hud.h"

void DrawHUD(const Player& p, Font customFont) {
    constexpr float fontSize = 16.0f;
    constexpr float spacing = 1.0f;
    //constexpr Color textColor = WHITE;
    constexpr Color tint = { 255, 255, 255, 255};

    // Score
    DrawTextEx(customFont, "Score:", {500, 10}, fontSize, spacing, tint);
    DrawTextEx(customFont, TextFormat("%08d", p.score), {560, 10}, fontSize, spacing, tint);

    // Lives
    DrawTextEx(customFont, "Lives:", {10, 460}, fontSize, spacing, tint);
    DrawTextEx(customFont, TextFormat("%d", p.lives), {70, 460}, fontSize, spacing, tint);

    // Bombs
    DrawTextEx(customFont, "Bombs:", {100, 460}, fontSize, spacing, tint);
    DrawTextEx(customFont, TextFormat("%d", p.bombs), {160, 460}, fontSize, spacing, tint);

    // Power
    DrawTextEx(customFont, "Power:", {190, 460}, fontSize, spacing, tint);
    DrawTextEx(customFont, TextFormat("%d", p.power), {250, 460}, fontSize, spacing, tint);


}

void AlwaysDrawHUD(Font customFont) {
    constexpr float fontSize = 16.0f;
    constexpr float spacing = 1.0f;
    constexpr Color tint = { 255, 255, 255, 255};

    // FPS
    DrawTextEx(customFont, TextFormat("%2ifps", GetFPS()), {590, 460}, fontSize, spacing, tint);
}