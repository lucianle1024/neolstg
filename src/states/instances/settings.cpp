//
// Created by lucianle1024 on 20/10/26.
//

#include "settings.h"
#include "../core/state_shared.h"
#include "../core/game_manager.h"
#include <raylib.h>

using namespace StateShared;

void Settings::Enter() {
    selectedIndex = 0;
    tempSettings = gameSettings;
}

void Settings::Update(float dt, GameManager& gm) {
    const auto& windowList = GetWindow();

    // Vertical selection
    if (IsKeyPressed(KEY_DOWN)) {
        selectedIndex = (selectedIndex + 1) % ItemCount;
        assets.PlaySFX("select");
    }
    if (IsKeyPressed(KEY_UP)) {
        selectedIndex = (selectedIndex - 1 + ItemCount) % ItemCount;
        assets.PlaySFX("select");
    }

    // Horizontal selection
    bool changedValue = false;
    if (IsKeyPressed(KEY_LEFT)) {
        switch (selectedIndex) {
            case ItemDifficulty:
                tempSettings.difficulty = static_cast<Difficulty>(
                    (static_cast<int>(tempSettings.difficulty) - 1 + 4) % 4
                );
                changedValue = true;
                break;
            case ItemLives:
                if (tempSettings.liveStock > 1) {
                    tempSettings.liveStock--;
                    changedValue = true;
                }
                break;
            case ItemBombs:
                if (tempSettings.bombStock > 0) {
                    tempSettings.bombStock--;
                    changedValue = true;
                }
                break;
            case ItemWindow:
                tempSettings.windowIndex = (
                    tempSettings.windowIndex - 1 +
                    static_cast<int>(windowList.size())) %
                    static_cast<int>(windowList.size());
                changedValue = true;
                break;
            default:
                break;
        }
    }

    if (IsKeyPressed(KEY_RIGHT)) {
        switch (selectedIndex) {
            case ItemDifficulty:
                tempSettings.difficulty = static_cast<Difficulty>(
                    (static_cast<int>(tempSettings.difficulty) + 1) % 4
                );
                changedValue = true;
                break;
            case ItemLives:
                if (tempSettings.liveStock < 5) {
                    tempSettings.liveStock++;
                    changedValue = true;
                }
                break;
            case ItemBombs:
                if (tempSettings.bombStock < 5) {
                    tempSettings.bombStock++;
                    changedValue = true;
                }
                break;
            case ItemWindow:
                tempSettings.windowIndex = (
                    tempSettings.windowIndex + 1) %
                    static_cast<int>(windowList.size());
                changedValue = true;
                break;
            default: break;
        }
    }

    if (changedValue) {
        assets.PlaySFX("select");
    }

    if (IsKeyPressed(KEY_Z)) {
        if (selectedIndex == ItemConfirm) {
            gameSettings = tempSettings;
            ApplyWindow(gameSettings);
            SaveSettings(gameSettings);
            assets.PlaySFX("ok");
        }
        else if (selectedIndex == ItemReset) {
            ResetSettings(gameSettings);
            assets.PlaySFX("ok");
        }
        else if (selectedIndex == ItemBack) {
            SaveSettings(gameSettings);
            assets.PlaySFX("cancel");
            gm.RequestMode(GameMode::Menu);
        }
    }

    if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_X)) {
        assets.PlaySFX("cancel");
        gm.RequestMode(GameMode::Menu);
    }
}

void Settings::Draw() {
    Font customFont = assets.GetFont("custom_font_0");
    const auto& windowList = GetWindow();

    std::vector<std::string> options = {
        "Window < " + windowList[tempSettings.windowIndex].name + " >",
        "Difficulty < " + GetDifficulty(tempSettings.difficulty) + " >",
        "PlayerStock < " + std::to_string(tempSettings.liveStock) + " >",
        "BombStock < " + std::to_string(tempSettings.bombStock) + " >",
        "Confirm",
        "Reset",
        "Back"
    };

    std::string title = "Options";
    auto titleColor = WHITE;
    float centerX = 100.0f;
    float columnX = 100.0f;
    float titleX = 100.0f;
    float titleY = 150.0f;
    float optionStartY = 200.0f;
    float itemSpacing = 16.0f;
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
