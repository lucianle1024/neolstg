//
// Created by lucianle1024 on 9/11/26.
//

#include "game_clear.h"
#include "../core/state_shared.h"
#include "../core/game_manager.h"
#include <raylib.h>

using namespace StateShared;

void GameClear::Enter() {
    selectedIndex = 0;
    assets.StopBGM();
    assets.PlaySFX("ok");
}

void GameClear::Update(float dt, GameManager& gm) {
    UpdateSelection(selectedIndex, options.size(), assets);

    if (IsKeyPressed(KEY_Z)) {
        if (selectedIndex == 0) {
            gm.RequestMode(GameMode::Scoreboard);
        }
        else if (selectedIndex == 1) {
            gm.RequestMode(GameMode::Menu);
        }
    }
}

void GameClear::Draw() {
    Font customFont = assets.GetFont("custom_font_0");

    std::string title = "game clear placeholder";
    auto titleColor = GOLD;

    float centerX = -1.0f;
    float columnX = -1.0f;
    float titleX = -1.0f;
    float titleY = 130.0f;
    float optionStartY = 240.0f;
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

