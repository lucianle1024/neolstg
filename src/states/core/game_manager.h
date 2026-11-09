//
// Created by lucianle1024 on 3/11/26.
//

#ifndef NEOLSTG_GAME_MANAGER_H
#define NEOLSTG_GAME_MANAGER_H

#include "game_mode.h"
#include "../instances/menu.h"
#include "../instances/playing.h"
#include "../instances/settings.h"
#include "../instances/scoreboard.h"
#include "../instances/game_over.h"
#include "../instances/game_clear.h"
#include <string>

class GameManager {
public:
    GameMode currentMode = GameMode::Menu;
    GameMode wantedMode = GameMode::Menu;
    bool quit = false;

    Menu menu;
    Playing playing;
    Settings settings;
    Scoreboard scoreboard;
    GameOver gameOver;
    GameClear gameClear;

    GameManager(
        Assets& assets,
        ScoreSystem& scoreSystem,
        Debug& debug,
        GameSettings& gameSettings
    ) : menu(assets),
        playing(assets, scoreSystem, debug, gameSettings),
        settings(assets, gameSettings),
        scoreboard(assets, scoreSystem),
        gameOver(assets),
        gameClear(assets)
    {
        menu.Enter();
    }

    void RequestMode(GameMode newMode) {
        wantedMode = newMode;
    }

    void Update(float dt);
    void DrawOffscreen();
    void Draw();

    [[nodiscard]] std::string GetCurrentModeName() const;

private:
    void ApplyModeTransition();
};

#endif //NEOLSTG_GAME_MANAGER_H
