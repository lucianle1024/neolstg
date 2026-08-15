#include <raylib.h>
#include <string>
#include <algorithm>

int main() {
    constexpr int gameWidth = 800;
    constexpr int gameHeight = 600;
    constexpr int canvasWidth = 640;
    constexpr int canvasHeight = 480;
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
    constexpr float frameWidth = 32.0f;
    constexpr float frameHeight = 48.0f;

    // Player state
    float playerX = canvasWidth / 2.0f;
    float playerY = canvasHeight / 2.0f;
    constexpr float playerSpeed = 300.0f;
    constexpr float playerFocusSpeed = 150.0f;
    constexpr float playerHitboxRadius = 4.0f;
    // constexpr float playerBody = 16.0f;

    // Player sprite frame
    int playerFrame = 0;

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();

        // player movement
        float speed = IsKeyDown(KEY_LEFT_SHIFT) ? playerFocusSpeed : playerSpeed;
        if (IsKeyDown(KEY_RIGHT)) {
            playerX += speed * dt;
            playerFrame = 3;
        }
        else if (IsKeyDown(KEY_LEFT)) {
            playerX -= speed * dt;
            playerFrame = 2;
        }
        else {
            playerFrame = 0;
        }
        if (IsKeyDown(KEY_UP)) playerY -= speed * dt;
        if (IsKeyDown(KEY_DOWN)) playerY += speed * dt;

        // Clamp player inside canvas (boundary)
        playerX = std::clamp(playerX, frameWidth / 2.0f, canvasWidth - frameWidth / 2.0f);
        playerY = std::clamp(playerY, frameHeight / 2.0f, canvasHeight - frameHeight / 2.0f);

        // Draw into the canvas
        BeginTextureMode(canvas);
            ClearBackground(PURPLE);

            // Draw player sprite (frame 0 = idle)
            Rectangle frameSrc = {
                static_cast<float>(playerFrame) * frameWidth,
                0,
                frameWidth,
                frameHeight
            }; // which frame to cut from the sheet

            Rectangle frameDst = {
                playerX - frameWidth / 2.0f,  // center the sprite on playerX
                playerY - frameHeight / 2.0f,  // center the sprite on playerY
                frameWidth,
                frameHeight
            };

        DrawTexturePro(playerSheet, frameSrc, frameDst, { 0, 0 }, 0.0f, WHITE);
        DrawCircleV({ playerX, playerY }, playerHitboxRadius, GREEN);

        EndTextureMode();

        // Scale canvas to fit the window
        auto screenWidth = static_cast<float>(GetScreenWidth());
        auto screenHeight = static_cast<float>(GetScreenHeight());
        float scale = std::min(screenWidth / canvasWidth, screenHeight / canvasHeight);
        float offsetX = (screenWidth - canvasWidth * scale) / 2.0f;
        float offsetY = (screenHeight - canvasHeight * scale) / 2.0f;

        Rectangle src = { 0, 0, static_cast<float>(canvasWidth), -static_cast<float>(canvasHeight) }; // negative flips Y
        Rectangle dst = { offsetX, offsetY, canvasWidth * scale, canvasHeight * scale };
  
        // Draw the canvas to the screen
        BeginDrawing();
            ClearBackground(BLACK);
            DrawTexturePro(canvas.texture, src, dst, {0, 0}, 0.0f, WHITE);
        EndDrawing();

    }

    UnloadTexture(playerSheet);
    UnloadRenderTexture(canvas);
    CloseWindow();
    return 0;
}