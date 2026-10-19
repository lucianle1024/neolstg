#define SOL_ALL_SAFETIES_ON 1
#include <sol/sol.hpp>
#include <raylib.h>
#include <string>
#include <algorithm>

#include "states/instances/game_over.hpp"
#include "systems/config.h"
#include "systems/assets.h"
#include "systems/hud.h"
#include "systems/debug.h"
#include "states/core/game_state.hpp"
#include "states/instances/playing.hpp"
#include "states/instances/menu.hpp"
#include "states/instances/pause.hpp"

int main() {
    constexpr int gameW = Config::CANVAS_W * 2;
    constexpr int gameH = Config::CANVAS_H * 2;
    
    const std::string title = "Neo L-STG";

    InitWindow(gameW, gameH, title.c_str());
    // SetWindowState(FLAG_WINDOW_RESIZABLE);
    SetExitKey(KEY_NULL);

    SetTargetFPS(60);

    // Create virtual canvas
    RenderTexture2D canvas = LoadRenderTexture(
        static_cast<int>(Config::CANVAS_W),
        static_cast<int>(Config::CANVAS_H)
    );

    InitAudioDevice();

    // Load assets manager
    Assets assets;
    assets.LoadAllAssets();

    ScoreSystem scoreSystem;
    scoreSystem.Init();

    Debug debug;

    Playing playing(assets, scoreSystem, debug);
    Menu menu(assets);
    Pause pause(assets);
    GameOver gameOver(assets);

    StateManager sm;
    sm.playing = &playing;
    sm.menu = &menu;
    sm.pause = &pause;
    sm.game_over = &gameOver;

    sm.SwitchState(sm.menu);

    // Game loop
    while (!WindowShouldClose() && !sm.quit) {
        float dt = GetFrameTime();

        HandleDebugInput(debug);

        assets.UpdateBGM();
        sm.Update(dt);

        sm.DrawOffscreen();

        // Draw into the canvas
        BeginTextureMode(canvas);
            ClearBackground(BLACK);
            sm.Draw();
            Font customFont = assets.GetFont("custom_font_0");
            AlwaysDrawHUD(customFont);
            DrawDebugHUD(debug, assets, sm.GetCurrentState());
        EndTextureMode();

        // Scale canvas to fit the window
        auto screenW = static_cast<float>(GetScreenWidth());
        auto screenH = static_cast<float>(GetScreenHeight());
        float scale = std::min(screenW / Config::CANVAS_W, screenH / Config::CANVAS_H);
        float offsetX = (screenW - Config::CANVAS_W * scale) / 2.0f;
        float offsetY = (screenH - Config::CANVAS_H * scale) / 2.0f;

        Rectangle canvasSrc = { 0, 0, static_cast<float>(Config::CANVAS_W), -static_cast<float>(Config::CANVAS_H) }; // negative flips Y
        Rectangle canvasDst = { offsetX, offsetY, Config::CANVAS_W * scale, Config::CANVAS_H * scale };

        // Draw the canvas to the screen
        BeginDrawing();
            ClearBackground(BLACK);
            DrawTexturePro(canvas.texture, canvasSrc, canvasDst, {0, 0}, 0.0f, WHITE);
        EndDrawing();
    }

    UnloadRenderTexture(canvas);

    CloseWindow();

    return 0;
}
