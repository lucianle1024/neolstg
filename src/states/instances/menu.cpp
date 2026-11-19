//
// Created by lucianle1024 on 2/9/26.
//

#include <raylib.h>
#include "menu.h"
#include "../core/game_manager.h"
#include "../core/state_shared.h"
#include "../../systems/config.h"

using namespace StateShared;

void Menu::Enter() {
    //assets.PlayBGM("menu");
}

void Menu::Update(float dt, GameManager& gm) {
    UpdateSelection(selectedIndex, options.size(), assets);

    if (IsKeyPressed(KEY_Z)) {
        if (selectedIndex == 0) {
            // Start Game
            gm.RequestMode(GameMode::Playing);
        }
        else if (selectedIndex == 1) {
            assets.PlaySFX("ok");
            gm.RequestMode(GameMode::Scoreboard);
        }
        else if (selectedIndex == 2) {
            gm.RequestMode(GameMode::Settings);
        }
        else if (selectedIndex == options.size() - 1) {
            // Final option: Quit
            gm.RequestMode(GameMode::Quit);
        }
    }
}

void Menu::Draw() {
    Font customFont = assets.GetFont("custom_font_0");
    std::string title = "Codename PsCl-98";
    auto titleColor = WHITE;
    float centerX = -1.0f;
    float columnX = -1.0f;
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

    std::string ver = "Prototype ver.";
    DrawTextEx(
        customFont,
        ver.c_str(),
        {10, Config::CANVAS_H - 40},
        16.0f,
        1.0f,
        WHITE
    );

    std::string copyright = "(c) 2026 LucianTL";
    DrawTextEx(
        customFont,
        copyright.c_str(),
        {10, Config::CANVAS_H - 20},
        16.0f,
        1.0f,
        WHITE
    );
}