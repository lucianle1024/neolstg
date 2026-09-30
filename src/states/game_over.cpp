//
// Created by lucianle1024 on 14/9/26.
//

#include "game_over.hpp"
#include "playing.hpp"
#include <raylib.h>
#include "../systems/config.h"

void GameOver::Enter() {
    selectedIndex = 0;
    assets.StopBGM();
}

void GameOver::Update(float dt, StateManager& sm) {
    if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_DOWN)) {
        assets.PlaySFX("select");
    }

    if (IsKeyPressed(KEY_Z)) {
        assets.PlaySFX("ok");
    }

    if (IsKeyPressed(KEY_ESCAPE)) {
        assets.PlaySFX("cancel");
    }

    if (IsKeyPressed(KEY_DOWN)) {
        selectedIndex++;
        if (selectedIndex >= options.size()) selectedIndex = 0;
    }

    if (IsKeyPressed(KEY_UP)) {
        selectedIndex--;
        if (selectedIndex < 0) selectedIndex = static_cast<int>(options.size()) - 1;
    }

    if (IsKeyPressed(KEY_Z)) {
        if (selectedIndex == 0) {
            sm.playing->Reset();
            sm.SwitchState(sm.playing);
        }
        else if (selectedIndex == options.size() - 1) {
            sm.SwitchState(sm.menu);
        }
    }
}

void GameOver::Draw() {
    Font customFont = assets.GetFont("custom_font_0");

    Vector2 titleSize = MeasureTextEx(customFont, "GAME OVER", 30, 1);
    float titleX = (Config::CANVAS_W / 2.0f) - (titleSize.x / 2.0f);
    DrawTextEx(customFont, "GAME OVER", {titleX, 150}, 30, 1, RED);

    for (int i = 0; i < options.size(); i++) {
        std::string text = "> " + options[i] + " <";
        Vector2 size = MeasureTextEx(customFont, text.c_str(), 20, 1);
        Vector2 selectSize = MeasureTextEx(customFont, "> ", 20, 1);
        float xPos = (Config::CANVAS_W / 2.0f) - (size.x / 2.0f);
        int yPos = 250 + (i * 40);

        if (i == selectedIndex) {
            DrawTextEx(customFont, text.c_str(), {xPos, static_cast<float>(yPos)}, 20, 1, YELLOW);
        }
        else {
            DrawTextEx(customFont, options[i].c_str(), {xPos + selectSize.x, static_cast<float>(yPos)}, 20, 1, GRAY);
        }
    }
}
