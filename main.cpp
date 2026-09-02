#define SOL_ALL_SAFETIES_ON 1
#include <sol/sol.hpp>
#include <raylib.h>
#include <string>
#include <algorithm>
#include "src/player.hpp"
#include "src/bullets.hpp"
#include "src/enemy.hpp"
#include "src/collision.hpp"
#include "src/vfx.hpp"
#include "src/item.hpp"
#include "src/hud.hpp"

int main() {
    constexpr int gameWidth = 800;
    constexpr int gameHeight = 600;
    constexpr float canvasWidth = 640.0f;
    constexpr float canvasHeight = 480.0f;
    const std::string title = "Test";

    InitWindow(gameWidth, gameHeight, title.c_str());
    // SetWindowState(FLAG_WINDOW_RESIZABLE);

    Font customFont = LoadFont("assets/fonts/pc-9800.ttf");

    SetTargetFPS(60);

    // Create virtual canvas
    RenderTexture2D canvas = LoadRenderTexture(
        static_cast<int>(canvasWidth),
        static_cast<int>(canvasHeight)
    );

    // Load player spritesheet
    Texture2D playerSheet = LoadTexture("assets/sprites/pl00.png");
    Texture2D objectsSheet = LoadTexture("assets/sprites/objects.png");
    Image enemyImg = LoadImage("assets/sprites/enemies.png");
    Texture2D enemySheet = LoadTextureFromImage(enemyImg);

    ImageFormat(&enemyImg, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
    Color* pixels = LoadImageColors(enemyImg);
    for (int i = 0; i < enemyImg.width * enemyImg.height; i++) {
        if (pixels[i].a > 0) {
            pixels[i].r = 255;
            pixels[i].g = 255;
            pixels[i].b = 255;
        }
    }

    for (int y = 0; y < enemyImg.height; y++) {
        for (int x = 0; x < enemyImg.width; x++) {
            ImageDrawPixel(&enemyImg, x, y, pixels[y * enemyImg.width + x]);
        }
    }

    Texture2D flash = LoadTextureFromImage(enemyImg);
    UnloadImageColors(pixels);
    UnloadImage(enemyImg);

    // Create entities
    Player player;
    BulletPool playerBullets;
    BulletPool enemyBullets;

    std::vector<Enemy> enemies;
    std::vector<VFXInstance> vfxList;
    std::vector<Item> items;

    sol::state lua;

    lua.open_libraries(sol::lib::base, sol::lib::math, sol::lib::string, sol::lib::coroutine, sol::lib::table);

    lua["spawn_enemy"] = [&enemies](int type, float x, float y, float vx, float vy) -> int {
        auto eType = static_cast<EnemyType>(type);
        return spawnEnemy(enemies, eType, x, y, vx, vy);
    };

    lua["get_enemy_pos"] = [&enemies](int id) -> std::tuple<float, float> {
        for (const auto& e : enemies) {
            if (e.id == id && e.alive) {
                return {e.x, e.y};
            }
        }
        // If enemy is dead or off-screen, return a dummy position off-screen
        return {-1000.0f, -1000.0f};
    };

    lua["set_enemy_pos"] = [&enemies](int id, float x, float y) {
        for (auto& e : enemies) {
            if (e.id == id && e.alive) {
                e.x = x;
                e.y = y;

                // Kill C++ momentum so Lua has full control
                e.vx = 0.0f;
                e.vy = 0.0f;
                return;
            }
        }
    };

    lua["get_player_pos"] = [&player]() -> std::tuple<float, float> {
        return {player.x, player.y};
    };

    lua["spawn_bullet"] = [&enemyBullets](float x, float y, float vx, float vy, float radius, int frame, int type) {
        enemyBullets.spawn(x, y, vx, vy, radius, frame, type);
    };

    sol::load_result script = lua.load_file("scripts/stages/stage0.lua");
    sol::coroutine stageRunner = script;

    //spawnEnemy(enemies, EnemyType::Entity1, 320.0f, 60.0f, 0.0f, 0.0f);

    // constexpr float playerBody = 16.0f;

    // Game loop
    while (!WindowShouldClose()) {
        float dt = GetFrameTime();

        // Update entities
        updatePlayer(player, dt, canvasWidth, canvasHeight);
        updateBullets(playerBullets, dt, canvasWidth, canvasHeight);
        updateBullets(enemyBullets, dt, canvasWidth, canvasHeight);
        updateEnemy(enemies, dt, canvasWidth, canvasHeight, enemyBullets, player);
        updateVFX(vfxList, dt);
        updateItem(items, dt, canvasHeight);

        checkCollision(player, enemies, playerBullets, enemyBullets, vfxList, items);

        if (stageRunner.valid() && stageRunner.runnable()) {
            auto result = stageRunner();
            if (!result.valid()) {
                sol::error err = result;
                std::cout << "\n\n========================================\n";
                std::cout << "[CRITICAL LUA ERROR] " << err.what() << "\n";
                std::cout << "========================================\n\n";
            }
        }

        // Player shooting logic (temporary, lives in main for now)
        if (IsKeyDown(KEY_Z) && player.shootCooldown <= 0.0f) {
            player.shootCooldown = 0.08f;
            playerShoot(player, playerBullets);
        }

        // Draw into the canvas
        BeginTextureMode(canvas);

            ClearBackground(PURPLE);

            drawBullets(playerBullets, objectsSheet, PlayerBulletSpriteTable, false);
            drawPlayer(player, playerSheet, false);

            drawEnemy(enemies, enemySheet, flash, false);
            drawBullets(enemyBullets, objectsSheet, EnemyBulletSpriteTable, false);

            drawVFX(vfxList, objectsSheet, playerSheet);

            drawItem(items, objectsSheet, false);

            drawHUD(player, customFont);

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
    UnloadTexture(enemySheet);
    UnloadTexture(flash);
    UnloadFont(customFont);

    UnloadRenderTexture(canvas);

    CloseWindow();

    return 0;
}