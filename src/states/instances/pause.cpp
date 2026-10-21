//
// Created by lucianle1024 on 6/9/26.
//

#include "pause.hpp"
#include "playing.hpp"
#include "../../systems/config.h"
#include "../core/state_shared.h"

using namespace StateShared;

void Pause::Enter() {
    // Reset selected index, and music stops?
    selectedIndex = 0;
}

void Pause::Update(float dt, StateManager& sm) {
    UpdateSelection(selectedIndex, options.size(), assets);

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
    std::string title = "PAUSE";
    auto titleColor = WHITE;
    float centerX = Config::AREA_OFFSET_X + (Config::AREA_W / 2.0f);
    float columnX = -1.0f;
    float titleX = -1.0f;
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
