//
// Created by lucianle1024 on 15/10/26.
//

#include <raylib.h>
#include "debug.h"

void HandleDebugInput(Debug& debug) {
    if (!debug.allow) return;

    if (IsKeyPressed(KEY_Q)) {
        debug.active = !debug.active;

        if (!debug.active && debug.pause) {
            debug.pause = false;
        }
    }

    if (!debug.active) return;

    if (IsKeyPressed(KEY_W)) {
        debug.pause = !debug.pause;
    }

    if (IsKeyPressed(KEY_E)) {
        debug.invincible = !debug.invincible;
    }
}

static void DebugLine(Font customFont, int& row, const std::string& text, Color color) {
    constexpr int FONT_SIZE = 16;
    constexpr int OFFSET_X = 10;
    constexpr int SPACING_Y = 14;
    constexpr int SPACING = 1;
    constexpr float ALPHA = 0.5;

    DrawTextEx(
        customFont,
        text.c_str(),
        {OFFSET_X, static_cast<float>(SPACING_Y * row++)},
        FONT_SIZE,
        SPACING,
        Fade(color, ALPHA)
    );
}

void DrawDebugHUD(const Debug& debug, Assets& assets, const std::string& currentState) {
    if (!debug.allow) return;
    if (!debug.active) return;

    Font customFont = assets.GetFont("custom_font_0");
    int row = 0;

    DebugLine(customFont, row, "LucianTL's STGDebugger v0.01b", YELLOW);

    std::string winInfo = std::to_string(GetScreenWidth()) + "x" + std::to_string(GetScreenHeight());
    if (IsWindowState(FLAG_BORDERLESS_WINDOWED_MODE)) {
        winInfo = " (BorderlessFS)";
    }
    else if (IsWindowFullscreen()) {
        winInfo = " (Fullscreen)";
    }
    // else {
    //     winInfo += " (Windowed)";
    // }

    DebugLine(customFont, row, "Window: " + winInfo, WHITE);

    DebugLine(customFont, row, "CurrentState: " + currentState, WHITE);

    DebugLine(customFont, row, "CurrentBGM: " + assets.GetCurrentBGM(), WHITE);
}

void DrawDebugHUDPlaying(
    Assets& assets,
    const Debug& debug,
    int stageIndex,
    int stageFrames,
    const BG& bg,
    const EnemyPool& enemyPool,
    const BulletPool& enemyBulletPool,
    const Player& player
) {
    if (!debug.allow) return;
    if (!debug.active) return;

    Font customFont = assets.GetFont("custom_font_0");
    int row = 4;

    std::string currentStage = std::to_string(stageIndex);
    DebugLine(customFont, row, "Stage: " + currentStage, WHITE);

    float seconds = static_cast<float>(stageFrames) / static_cast<float>(GetFPS());
    std::string currentFrames = std::to_string(stageFrames) + TextFormat(" (%.1fs)", seconds);
    DebugLine(customFont, row, "StageFrames: " + currentFrames, WHITE);

    DebugLine(customFont, row, "CurrentBG: " + GetBGName(bg), WHITE);

    // Self-reminder: static_cast<int>(bg.scrollSpeed) for cleaner numbers (optional)
    std::string currentBGSpeed = bg.loaded ? std::to_string(bg.scrollSpeed) : "none";
    DebugLine(customFont, row, "CurrentBGSpeed: " + currentBGSpeed, WHITE);

    std::string enemyInRAM = std::to_string(enemyPool.count);
    DebugLine(customFont, row, "EnemyInRAM: " + enemyInRAM, WHITE);

    std::string bulletInRAM = std::to_string(enemyBulletPool.count);
    DebugLine(customFont, row, "BulletInRAM: " + bulletInRAM, WHITE);

    if (debug.invincible || player.invincible) {
        DebugLine(customFont, row, "Invincibility Active", GREEN);
    }

    if (debug.hit) {
        DebugLine(customFont, row, "Collision Hit", RED);
    }
}