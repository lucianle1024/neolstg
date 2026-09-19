#define SOL_ALL_SAFETIES_ON 1
#include <sol/sol.hpp>
#include <raylib.h>
#include <string>
#include <algorithm>

#include "states/GameOver.hpp"
#include "systems/Config.hpp"
#include "systems/Assets.hpp"
#include "systems/HUD.hpp"
#include "states/GameState.hpp"
#include "states/Playing.hpp"
#include "states/Menu.hpp"
#include "states/Pause.hpp"

int main() {
    constexpr int game_w = 800;
    constexpr int game_h = 600;
    
    const std::string title = "Test";

    InitWindow(game_w, game_h, title.c_str());
    // SetWindowState(FLAG_WINDOW_RESIZABLE);
    SetExitKey(KEY_NULL);

    SetTargetFPS(60);

    // Create virtual canvas
    RenderTexture2D canvas = LoadRenderTexture(
        static_cast<int>(Config::canvas_w),
        static_cast<int>(Config::canvas_h)
    );

    // Load assets manager
    Assets assets;
    assets.LoadAllAssets();

    Playing playing(assets);
    Menu menu(assets);
    Pause pause(assets);
    GameOver game_over(assets);

    StateManager sm;
    sm.playing = &playing;
    sm.menu = &menu;
    sm.pause = &pause;
    sm.game_over = &game_over;

    sm.SwitchState(sm.menu);

    // Game loop
    while (!WindowShouldClose() && !sm.quit) {
        float delta_t = GetFrameTime();

        sm.Update(delta_t);

        // Draw into the canvas
        BeginTextureMode(canvas);
            ClearBackground(PURPLE);
            sm.Draw();
            Font custom_font = assets.GetFont("custom_font_0");
            AlwaysDrawHUD(custom_font);
        EndTextureMode();

        // Scale canvas to fit the window
        auto screen_w = static_cast<float>(GetScreenWidth());
        auto screen_h = static_cast<float>(GetScreenHeight());
        float scale = std::min(screen_w / Config::canvas_w, screen_h / Config::canvas_h);
        float offset_x = (screen_w - Config::canvas_w * scale) / 2.0f;
        float offset_y = (screen_h - Config::canvas_h * scale) / 2.0f;

        Rectangle canvas_src = { 0, 0, static_cast<float>(Config::canvas_w), -static_cast<float>(Config::canvas_h) }; // negative flips Y
        Rectangle canvas_dst = { offset_x, offset_y, Config::canvas_w * scale, Config::canvas_h * scale };

        // Draw the canvas to the screen
        BeginDrawing();
            ClearBackground(BLACK);
            DrawTexturePro(canvas.texture, canvas_src, canvas_dst, {0, 0}, 0.0f, WHITE);
        EndDrawing();
    }

    UnloadRenderTexture(canvas);

    CloseWindow();

    return 0;
}
