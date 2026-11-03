//
// Created by lucianle1024 on 14/9/26.
//

#include "game_over.h"
#include "playing.h"
#include <raylib.h>
#include "../core/state_shared.h"
#include "../core/game_manager.h"

using namespace StateShared;

void GameOver::Enter() {
    selectedIndex = 0;
    assets.StopBGM();
}

void GameOver::Update(float dt, GameManager& gm) {
    UpdateSelection(selectedIndex, options.size(), assets);

    if (IsKeyPressed(KEY_Z)) {
        if (selectedIndex == 0) {
            gm.RequestMode(GameMode::Playing);
        }
        else if (selectedIndex == options.size() - 1) {
            gm.RequestMode(GameMode::Menu);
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
    float titleFontSize = 16.0f;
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
