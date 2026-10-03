//
// Created by lucianle1024 on 6/9/26.
//

#include "pause.hpp"
#include "playing.hpp"
#include "../systems/config.h"

void Pause::Enter() {
    // Reset selected index, and music stops?
    selectedIndex = 0;
}

void Pause::Update(float dt, StateManager& sm) {
    if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_DOWN)) {
        assets.PlaySFX("select");
    }

    if (IsKeyPressed(KEY_Z)) {
        assets.PlaySFX("ok");
    }

    if (IsKeyPressed(KEY_ESCAPE)) {
        assets.PlaySFX("cancel");
    }

    if (IsKeyPressed(KEY_ESCAPE)) {
        sm.PopState();
        return;
    }

    if (IsKeyPressed(KEY_DOWN)) {
        selectedIndex++;

        // Warp to top if bottom is pushed
        if (selectedIndex >= options.size()) {
            selectedIndex = 0;
        }
    }

    if (IsKeyPressed(KEY_UP)) {
        selectedIndex--;

        // Warp to bottom if top is pushed
        if (selectedIndex < 0) {
            selectedIndex = static_cast<int>(options.size()) - 1;
        }
    }

    if (IsKeyPressed(KEY_Z)) {
        if (selectedIndex == 0) {
            // Resume Game
            sm.PopState();
        }
        else if (selectedIndex == 1) {
            sm.playing->Reset();
            sm.PopState();
        }
        else if (selectedIndex == options.size() - 1) {
            // Final option: Quit to menu
            sm.PopState();
            sm.SwitchState(sm.menu);
        }
    }
}

void Pause::Draw() {
    Font customFont = assets.GetFont("custom_font_0");
    float fontSize = 16.0f;

    float areaCenter = Config::AREA_OFFSET_X + (Config::AREA_W / 2.0f);
  
    // Pause title
    Vector2 titleSize = MeasureTextEx(customFont, "PAUSE", fontSize,1);
    float titleX = areaCenter - (titleSize.x / 2.0f);
    DrawTextEx(customFont, "PAUSE", {titleX, 150}, fontSize, 1, WHITE);

    // Pause options
    for (int i = 0; i < options.size(); i++) {
        std::string text = "> " + options[i] + " <";
        Vector2 size = MeasureTextEx(customFont, text.c_str(), fontSize ,1);
        Vector2 selectSize = MeasureTextEx(customFont, "> ", fontSize, 1);
            
        float xPos = areaCenter - (size.x / 2.0f); // Use areaCenter here!
        int yPos = static_cast<int>(titleX) + (i * 32);
  
        if (i == selectedIndex) {
            DrawTextEx(
                customFont,
                text.c_str(),
                {xPos, static_cast<float>(yPos)},
                fontSize,
                1,
                YELLOW
            );
        }
        else {
            // Self-reminder: remove + selectSize.x for "better" effect
            DrawTextEx(
                customFont,
                options[i].c_str(),
                {xPos + selectSize.x, static_cast<float>(yPos)},
                fontSize,
                1,
                GRAY
            );
        }
    }
}
