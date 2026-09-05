//
// Created by lucianle1024 on 2/9/26.
//

#include "Menu.hpp"
#include <raylib.h>

void Menu::Enter() {

}

void Menu::Update(float delta_t, StateManager& sm) {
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
            // Start Game
            sm.SwitchState(sm.playing);
        }
        else if (selected_index == options.size() - 1) {
            // Final option: Quit
            sm.quit = true;
        }
    }
}

void Menu::Draw() {
    Font custom_font = assets.GetFont("custom_font_0");

    DrawTextEx(custom_font, "Neo L-STG", {320, 100}, 40, 1, WHITE);

    // Loop through all options and draw them
    for (int i = 0; i < options.size(); i++) {
        int y_pos = 250 + (i * 40);
        
        if (i == selected_index) {
            std::string text = "> " + options[i];
            DrawTextEx(custom_font, text.c_str(), {300, static_cast<float>(y_pos)}, 20, 1, YELLOW);
        }
        else {
            DrawTextEx(custom_font, options[i].c_str(), {300, static_cast<float>(y_pos)}, 20, 1, GRAY);
        }
    }
}