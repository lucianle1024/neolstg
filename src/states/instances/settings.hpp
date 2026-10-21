//
// Created by lucianle1024 on 20/10/26.
//

#ifndef NEOLSTG_SETTINGS_HPP
#define NEOLSTG_SETTINGS_HPP

#include "../core/game_state.hpp"
#include "../../systems/assets.h"
#include "../../systems/game_settings.h"

class Settings : public GameState {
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

    void Enter() override;
    void Update(float dt, StateManager& sm) override;
    void Draw() override;
};

#endif //NEOLSTG_SETTINGS_HPP
