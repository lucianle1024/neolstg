//
// Created by lucianle1024 on 14/9/26.
//

#include "GameOver.hpp"
#include "Playing.hpp"
#include <raylib.h>
#include "../systems/Config.hpp"

void GameOver::Enter() {
    selected_index = 0;
}

void GameOver::Update(float delta_t, StateManager& sm) {
    if (IsKeyPressed(KEY_DOWN)) {
        selected_index++;
        if (selected_index >= options.size()) selected_index = 0;
    }

    if (IsKeyPressed(KEY_UP)) {
        selected_index--;
        if (selected_index < 0) selected_index = static_cast<int>(options.size()) - 1;
    }

    if (IsKeyPressed(KEY_Z)) {
        if (selected_index == 0) {
            sm.playing->Reset();
            sm.SwitchState(sm.playing);
        }
        else if (selected_index == options.size() - 1) {
            sm.SwitchState(sm.menu);
        }
    }
}

void GameOver::Draw() {
    Font custom_font = assets.GetFont("custom_font_0");

    Vector2 title_size = MeasureTextEx(custom_font, "GAME OVER", 30, 1);
    float title_x = (Config::canvas_w / 2.0f) - (title_size.x / 2.0f);
    DrawTextEx(custom_font, "GAME OVER", {title_x, 150}, 30, 1, RED);

    for (int i = 0; i < options.size(); i++) {
        std::string text = "> " + options[i] + " <";
        Vector2 size = MeasureTextEx(custom_font, text.c_str(), 20, 1);
        Vector2 select_size = MeasureTextEx(custom_font, "> ", 20, 1);
        float x_pos = (Config::canvas_w / 2.0f) - (size.x / 2.0f);
        int y_pos = 250 + (i * 40);

        if (i == selected_index) {
            DrawTextEx(custom_font, text.c_str(), {x_pos, static_cast<float>(y_pos)}, 20, 1, YELLOW);
        }
        else {
            DrawTextEx(custom_font, options[i].c_str(), {x_pos + select_size.x, static_cast<float>(y_pos)}, 20, 1, GRAY);
        }
    }
}
