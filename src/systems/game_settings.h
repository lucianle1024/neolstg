//
// Created by lucianle1024 on 20/10/26.
//

#ifndef NEOLSTG_GAME_SETTINGS_H
#define NEOLSTG_GAME_SETTINGS_H

#include <string>
#include <vector>

enum class Difficulty {
    Easy = 0,
    Normal = 1,
    Hard = 2,
    Lunatic = 3,
};

enum class WindowMode {
    Windowed,
    Fullscreen,
    BorderlessFS
};

struct Window {
    std::string name;
    int windowW;
    int windowH;
    WindowMode mode;
};

struct GameSettings {
    static constexpr int DEFAULT_LIVES = 2;
    static constexpr int DEFAULT_BOMBS = 3;

    Difficulty difficulty = Difficulty::Normal;
    int liveStock = DEFAULT_LIVES;
    int bombStock = DEFAULT_BOMBS;
    int windowIndex = 2;
};

const std::vector<Window>& GetWindow();
std::string GetDifficulty(Difficulty diff);

void ApplyWindow(const GameSettings& gameSettings);
void ResetSettings(GameSettings& gameSettings);

void LoadSettings(GameSettings& gameSettings);
void SaveSettings(const GameSettings& gameSettings);

#endif //NEOLSTG_GAME_SETTINGS_H
