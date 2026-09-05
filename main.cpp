#define SOL_ALL_SAFETIES_ON 1
#include <sol/sol.hpp>
#include <raylib.h>
#include <string>
#include <algorithm>
#include "src/systems/Assets.hpp"
#include "src/states/GameState.hpp"
#include "src/states/Playing.hpp"
#include "src/states/Menu.hpp"

int main() {
    constexpr int gameWidth = 800;
    constexpr int gameHeight = 600;
    constexpr float canvasWidth = 640.0f;
    constexpr float canvasHeight = 480.0f;
    const std::string title = "Test";

    InitWindow(gameWidth, gameHeight, title.c_str());
    // SetWindowState(FLAG_WINDOW_RESIZABLE);

    SetTargetFPS(60);

    // Create virtual canvas
    RenderTexture2D canvas = LoadRenderTexture(
        static_cast<int>(canvasWidth),
        static_cast<int>(canvasHeight)
    );

    // Load assets manager
    Assets assets;
    assets.LoadAllAssets();

    Playing playing(assets);
    Menu menu(assets);

    StateManager sm;
    sm.playing = &playing;
    sm.menu = &menu;

    sm.SwitchState(sm.menu);

    // Game loop
    while (!WindowShouldClose() && !sm.quit) {
        float delta_t = GetFrameTime();

        sm.Update(delta_t);

        // Draw into the canvas
        BeginTextureMode(canvas);

            ClearBackground(PURPLE);

            sm.Draw();

        EndTextureMode();

        // Scale canvas to fit the window
        auto screenWidth = static_cast<float>(GetScreenWidth());
        auto screenHeight = static_cast<float>(GetScreenHeight());
        float scale = std::min(screenWidth / canvasWidth, screenHeight / canvasHeight);
        float offsetX = (screenWidth - canvasWidth * scale) / 2.0f;
        float offsetY = (screenHeight - canvasHeight * scale) / 2.0f;

        Rectangle canvasSrc = { 0, 0, static_cast<float>(canvasWidth), -static_cast<float>(canvasHeight) }; // negative flips Y
        Rectangle canvasDst = { offsetX, offsetY, canvasWidth * scale, canvasHeight * scale };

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