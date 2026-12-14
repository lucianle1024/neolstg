//
// Created by lucianle1024 on 20/10/26.
//

#include "game_settings.h"
#include <raylib.h>
#include <fstream>
#include <iostream>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

static const std::string filePath = "data/system/settings.json";

static const std::vector<Window> windows = {
    {"640x400", 640, 400, WindowMode::Windowed},
    {"960x600", 960, 600, WindowMode::Windowed},
    {"1280x800", 1280, 800, WindowMode::Windowed},
    {"1600x1000", 1600, 1000, WindowMode::Windowed},
    {"Fullscreen", 0, 0, WindowMode::Fullscreen },
    {"BorderlessFS", 0, 0, WindowMode::BorderlessFS },
};

const std::vector<Window>& GetWindow() { return windows; }

std::string GetDifficulty(Difficulty diff) {
    switch (diff) {
        case Difficulty::Easy: return "Easy";
        case Difficulty::Normal: return "Normal";
        case Difficulty::Hard: return "Hard";
        case Difficulty::Lunatic: return "Lunatic";
    }
    return "Normal";
}

void ApplyWindow(const GameSettings& gameSettings) {
    if (gameSettings.windowIndex < 0 ||
        gameSettings.windowIndex >= static_cast<int>(windows.size())) return;

    const auto& window = windows[gameSettings.windowIndex];
    int monitor = GetCurrentMonitor();
    int monitorW = GetMonitorWidth(monitor);
    int monitorH = GetMonitorHeight(monitor);

    if (window.mode != WindowMode::Fullscreen && IsWindowFullscreen()) {
        ToggleFullscreen();
    }

    if (window.mode != WindowMode::BorderlessFS &&
        IsWindowState(FLAG_BORDERLESS_WINDOWED_MODE)) {
        ToggleBorderlessWindowed();
    }

    switch (window.mode) {
        case WindowMode::BorderlessFS:
            if (!IsWindowState(FLAG_BORDERLESS_WINDOWED_MODE)) {
                ToggleBorderlessWindowed();
            }
            break;
        case WindowMode::Fullscreen:
            if (!IsWindowFullscreen()) {
                SetWindowSize(monitorW, monitorH);
                ToggleFullscreen();
            }
            break;
        case WindowMode::Windowed:
            SetWindowSize(window.windowW, window.windowH);

            // Center window on screen
            int posX = (monitorW - window.windowW) / 2;
            int posY = (monitorH - window.windowH) / 2;
            SetWindowPosition(posX > 0 ? posX : 0, posY > 0 ? posY : 0);

            break;
    }
}

void ResetSettings(GameSettings& gameSettings) {
    gameSettings.difficulty = Difficulty::Normal;
    gameSettings.liveStock = GameSettings::DEFAULT_LIVES;
    gameSettings.bombStock = GameSettings::DEFAULT_BOMBS;
    gameSettings.windowIndex = 2;
    ApplyWindow(gameSettings);
}

void LoadSettings(GameSettings& gameSettings) {
    std::ifstream file(filePath);
    if (!file.is_open()) return;

    try {
        json j = json::parse(file);
        gameSettings.difficulty = static_cast<Difficulty>(j.value(
            "difficulty",
            static_cast<int>(Difficulty::Normal)
        ));
        gameSettings.liveStock = j.value("liveStock", GameSettings::DEFAULT_LIVES);
        gameSettings.bombStock = j.value("bombStock", GameSettings::DEFAULT_BOMBS);
        gameSettings.windowIndex = j.value("windowIndex", 1);
    }
    catch (const json::parse_error& e) {
        std::cerr << "Failed to parse " << filePath << ": " << e.what() << "\n";
    }
}

void SaveSettings(const GameSettings& gameSettings) {
    json j = {
        {"difficulty", static_cast<int>(gameSettings.difficulty)},
        {"liveStock", gameSettings.liveStock},
        {"bombStock", gameSettings.bombStock},
        {"windowIndex", gameSettings.windowIndex},
    };
    std::ofstream file(filePath);
    if (file.is_open()) {
        file << j.dump(4);
    }
}