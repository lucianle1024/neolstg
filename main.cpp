#include <raylib.h>
#include <string>
#include <algorithm>
#include "src/player.hpp"
#include "src/bullets.hpp"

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

    // Load player spritesheet
    Texture2D playerSheet = LoadTexture("assets/sprites/pl00.png");
    Texture2D objectsSheet = LoadTexture("assets/sprites/objects.png");

    // Create entities
    Player player;
    BulletPool playerBullets;

    // constexpr float playerBody = 16.0f;

    // Game loop
    while (!WindowShouldClose()) {
        float dt = GetFrameTime();

        // Update entities
        updatePlayer(player, dt, canvasWidth, canvasHeight);
        updateBullets(playerBullets, dt, canvasWidth, canvasHeight);

        // Player shooting logic (temporary, lives in main for now)
        if (IsKeyDown(KEY_Z) && player.shootCooldown <= 0.0f) {
            player.shootCooldown = 0.08f;
            playerBullets.spawn(player.x, player.y - 20.0f, 0.0f, -900.0f, 4.0f, 0, 0);
        }

        // Draw into the canvas
        BeginTextureMode(canvas);
        ClearBackground(PURPLE);

        drawBullets(playerBullets, objectsSheet, PlayerBulletSpriteTable, false);
        drawPlayer(player, playerSheet, false);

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
    UnloadTexture(playerSheet);
    UnloadTexture(objectsSheet);
    UnloadRenderTexture(canvas);
    CloseWindow();
    return 0;
}