//
// Created by lucianle1024 on 14/9/26.
//

#include "game_over.hpp"
#include "playing.hpp"
#include <raylib.h>
#include "../../systems/config.h"
#include "../core/state_shared.h"

using namespace StateShared;

void GameOver::Enter() {
    selectedIndex = 0;
    assets.StopBGM();
}

void GameOver::Update(float dt, StateManager& sm) {
    UpdateSelection(selectedIndex, options.size(), assets);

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
    std::string title = "Game Over";
    auto titleColor = RED;
    float centerX = -1.0f;
    float columnX = 100.0f;
    float titleX = 100.0f;
    float titleY = 150.0f;
    float optionStartY = 200.0f;
    float itemSpacing = 32.0f;
    float titleFontSize = 32.0f;
    float optionFontSize = 16.0f;

    DrawOption(
        customFont,
        title,
        titleColor,
        options,
        selectedIndex,
        centerX,
        columnX,
        titleX,
        titleY,
        optionStartY,
        itemSpacing,
        titleFontSize,
        optionFontSize
    );
}
