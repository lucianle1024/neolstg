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
    RenderTexture2D canvas = LoadRenderTexture(canvasWidth, canvasHeight);

    while (!WindowShouldClose()) {
        // Draw into the canvas
        BeginTextureMode(canvas);
            ClearBackground(PURPLE);
            DrawCircle(0,   0,   20, RED);    // top-left
            DrawCircle(640, 0,   20, GREEN);  // top-right
            DrawCircle(0,   480, 20, BLUE);   // bottom-left
            DrawCircle(640, 480, 20, YELLOW); // bottom-right
            DrawCircle(320, 240, 20, WHITE);  // center
        EndTextureMode();

        // Scale canvas to fit the window
        float screenWidth = static_cast<float>(GetScreenWidth());
        float screenHeight = static_cast<float>(GetScreenHeight());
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

    UnloadRenderTexture(canvas);
    CloseWindow();
    return 0;
}