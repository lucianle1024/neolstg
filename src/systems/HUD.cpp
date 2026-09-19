//
// Created by lucianle1024 on 5/9/26.
//

#include "HUD.hpp"

void DrawHUD(const Player& p, Font custom_font) {
    constexpr float font_size = 16.0f;
    constexpr float spacing = 1.0f;
    //constexpr Color text_color = WHITE;
    constexpr Color tint = { 255, 255, 255, 255};

    // Score
    DrawTextEx(custom_font, "Score:", {500, 10}, font_size, spacing, tint);
    DrawTextEx(custom_font, TextFormat("%08d", p.score), {560, 10}, font_size, spacing, tint);

    // Lives
    DrawTextEx(custom_font, "Lives:", {10, 460}, font_size, spacing, tint);
    DrawTextEx(custom_font, TextFormat("%d", p.lives), {70, 460}, font_size, spacing, tint);

    // Bombs
    DrawTextEx(custom_font, "Bombs:", {100, 460}, font_size, spacing, tint);
    DrawTextEx(custom_font, TextFormat("%d", p.bombs), {160, 460}, font_size, spacing, tint);

    // Power
    DrawTextEx(custom_font, "Power:", {190, 460}, font_size, spacing, tint);
    DrawTextEx(custom_font, TextFormat("%d", p.power), {250, 460}, font_size, spacing, tint);


}

void AlwaysDrawHUD(Font custom_font) {
    constexpr float font_size = 16.0f;
    constexpr float spacing = 1.0f;
    constexpr Color tint = { 255, 255, 255, 255};

    // FPS
    DrawTextEx(custom_font, TextFormat("%2ifps", GetFPS()), {590, 460}, font_size, spacing, tint);
}