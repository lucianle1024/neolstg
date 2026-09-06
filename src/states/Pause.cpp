//
// Created by lucianle1024 on 6/9/26.
//

#include "Pause.hpp"
#include "Playing.hpp"

void Pause::Enter() {
    // Reset selected index, and music stops?
    selected_index = 0;
}

void Pause::Update(float delta_t, StateManager& sm) {
    if (IsKeyPressed(KEY_ESCAPE)) {
        sm.PopState();
        return;
    }

    if (IsKeyPressed(KEY_DOWN)) {
        selected_index++;

        // Warp to top if bottom is pushed
        if (selected_index >= options.size()) {
            selected_index = 0;
        }
    }

    if (IsKeyPressed(KEY_UP)) {
        selected_index--;

        // Warp to bottom if top is pushed
        if (selected_index < 0) {
            selected_index = static_cast<int>(options.size()) - 1;
        }
    }

    if (IsKeyPressed(KEY_Z)) {
        if (selected_index == 0) {
            // Resume Game
            sm.PopState();
        }
        else if (selected_index == 1) {
            sm.playing->Reset();
            sm.PopState();
        }
        else if (selected_index == options.size() - 1) {
            // Final option: Quit to menu
            sm.PopState();
            sm.SwitchState(sm.menu);
        }
    }
}

void Pause::Draw() {
    Font custom_font = assets.GetFont("custom_font_0");

    Vector2 title_size = MeasureTextEx(custom_font, "PAUSE", 30 ,1);
    float title_x = (640.0f / 2.0f) - (title_size.x / 2.0f);
    DrawTextEx(custom_font, "PAUSE", {title_x, 150}, 30, 1, WHITE);

    // Loop through all options and draw them
    for (int i = 0; i < options.size(); i++) {
        std::string text = "> " + options[i] + " <";
        Vector2 size = MeasureTextEx(custom_font, text.c_str(), 20 ,1);
        Vector2 select_size = MeasureTextEx(custom_font, "> ", 20, 1);
        float x_pos = (640.0f / 2.0f) - (size.x / 2.0f);
        int y_pos = 250 + (i * 40);

        if (i == selected_index) {
            DrawTextEx(custom_font, text.c_str(), {x_pos, static_cast<float>(y_pos)}, 20, 1, YELLOW);
        }
        else {
            // Self-reminder: remove + select_size.x for "better" effect
            DrawTextEx(custom_font, options[i].c_str(), {x_pos + select_size.x, static_cast<float>(y_pos)}, 20, 1, GRAY);
        }
    }
}
