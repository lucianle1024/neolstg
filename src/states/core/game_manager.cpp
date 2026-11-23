//
// Created by lucianle1024 on 3/11/26.
//

#include "game_manager.h"

void GameManager::ApplyModeTransition() {
    if (wantedMode == currentMode) return;

    // Exit old mode
    if (currentMode == GameMode::Playing) {
        playing.Exit();
    }

    currentMode = wantedMode;

    // Enter new mode
    switch (currentMode) {
        case GameMode::Menu:
            menu.Enter();
            break;
        case GameMode::ShotSelect:
            shotSelect.Enter();
            break;
        case GameMode::Playing:
            playing.Enter();
            break;
        case GameMode::Settings:
            settings.Enter();
            break;
        case GameMode::Scoreboard:
            scoreboard.Enter();
            break;
        case GameMode::GameOver:
            gameOver.Enter();
            break;
        case GameMode::Quit:
            quit = true;
            break;
        default:
            break;
    }
}

void GameManager::Update(float dt) {
    ApplyModeTransition();

    if (quit) return;

    switch (currentMode) {
        case GameMode::Menu:
            menu.Update(dt, *this);
            break;
        case GameMode::ShotSelect:
            shotSelect.Update(dt, *this);
            break;
        case GameMode::Playing:
            playing.Update(dt, *this);
            break;
        case GameMode::Settings:
            settings.Update(dt, *this);
            break;
        case GameMode::Scoreboard:
            scoreboard.Update(dt, *this);
            break;
        case GameMode::GameOver:
            gameOver.Update(dt, *this);
            break;
        case GameMode::Quit:
            quit = true;
            break;
    }
}

void GameManager::DrawOffscreen() {
    if (currentMode == GameMode::Playing) {
        playing.DrawOffscreen();
    }
}

void GameManager::Draw() {
    switch (currentMode) {
        case GameMode::Menu:
            menu.Draw();
            break;
        case GameMode::ShotSelect:
            shotSelect.Draw();
            break;
        case GameMode::Playing:
            playing.Draw();
            break;
        case GameMode::Settings:
            settings.Draw();
            break;
        case GameMode::Scoreboard:
            scoreboard.Draw();
            break;
        case GameMode::GameOver:
            gameOver.Draw();
            break;
        default:
            break;
    }
}

std::string GameManager::GetCurrentModeName() const {
    switch (currentMode) {
        case GameMode::Menu:
            return "menu";
        case GameMode::ShotSelect:
            return "shot_select";
        case GameMode::Playing:
            return "playing";
        case GameMode::Settings:
            return "options";
        case GameMode::Scoreboard:
            return "scoreboard";
        case GameMode::GameOver:
            return "game_over";
        default:
            return "unknown";
    }
}