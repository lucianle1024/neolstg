//
// Created by lucianle1024 on 23/11/26.
//

#include <raylib.h>
#include "shot_select.h"
#include "../core/game_manager.h"
#include "../core/state_shared.h"
#include "../../entity_data/shot_data.h"

using namespace StateShared;

void ShotSelect::Enter() {
    selectedIndex = 0;
}

void ShotSelect::Update(float dt, GameManager& gm) {
    UpdateSelection(selectedIndex, options.size(), assets);

    if (IsKeyPressed(KEY_Z)) {
        assets.PlaySFX("ok");

        if (selectedIndex == 0) {
            gm.playing.SetShotType(ShotType::Homing);
        }
        else if (selectedIndex == 1) {
            gm.playing.SetShotType(ShotType::Forward);
        }
        else if (selectedIndex == options.size() - 1) {
            gm.playing.SetShotType(ShotType::Spread);
        }

        gm.RequestMode(GameMode::Playing);
    }

    if (IsKeyPressed(KEY_X) || IsKeyPressed(KEY_ESCAPE)) {
        assets.PlaySFX("cancel");
        gm.RequestMode(GameMode::Menu);
    }
}

void ShotSelect::Draw() {
    Font customFont = assets.GetFont("custom_font_0");
    std::string title;
    auto titleColor = WHITE;
    float centerX = -1.0f;
    float columnX = 100.0f;
    float titleX = -1.0f;
    float titleY = 30.0f;
    float optionStartY = 200.0f;
    float itemSpacing = 24.0f;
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