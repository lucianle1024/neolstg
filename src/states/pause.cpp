//
// Created by lucianle1024 on 6/9/26.
//

#include "pause.hpp"
#include "playing.hpp"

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

    Vector2 titleSize = MeasureTextEx(customFont, "PAUSE", 30 ,1);
    float titleX = (640.0f / 2.0f) - (titleSize.x / 2.0f);
    DrawTextEx(customFont, "PAUSE", {titleX, 150}, 30, 1, WHITE);

    // Loop through all options and draw them
    for (int i = 0; i < options.size(); i++) {
        std::string text = "> " + options[i] + " <";
        Vector2 size = MeasureTextEx(customFont, text.c_str(), 20 ,1);
        Vector2 selectSize = MeasureTextEx(customFont, "> ", 20, 1);
        float xPos = (640.0f / 2.0f) - (size.x / 2.0f);
        int yPos = 250 + (i * 40);

        if (i == selectedIndex) {
            DrawTextEx(customFont, text.c_str(), {xPos, static_cast<float>(yPos)}, 20, 1, YELLOW);
        }
        else {
            // Self-reminder: remove + selectSize.x for "better" effect
            DrawTextEx(customFont, options[i].c_str(), {xPos + selectSize.x, static_cast<float>(yPos)}, 20, 1, GRAY);
        }
    }
}
