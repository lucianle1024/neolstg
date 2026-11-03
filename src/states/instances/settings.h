//
// Created by lucianle1024 on 20/10/26.
//

#ifndef NEOLSTG_SETTINGS_H
#define NEOLSTG_SETTINGS_H

#include "../../systems/assets.h"
#include "../../systems/game_settings.h"

class GameManager;

class Settings{
private:
    Assets& assets;
    GameSettings& gameSettings;
    GameSettings tempSettings;

    enum OptionItem {
        ItemWindow = 0,
        ItemDifficulty,
        ItemLives,
        ItemBombs,
        ItemConfirm,
        ItemReset,
        ItemBack,
        ItemCount
    };

    int selectedIndex = 0;

public:
    Settings(Assets& a, GameSettings& gs) : assets(a), gameSettings(gs) {}

    void Enter();
    void Update(float dt, GameManager& sm);
    void Draw();
};

#endif //NEOLSTG_SETTINGS_H
