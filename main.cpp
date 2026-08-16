#include <raylib.h>
#include <string>
#include <algorithm>
#include <entt/entt.hpp>
#include "src/components.hpp"

void MovementSystem(entt::registry& world, float dt) {
    auto view = world.view<Position, Velocity>();
    for (auto entity : view) {
        auto& pos = view.get<Position>(entity);
        auto& vel = view.get<Velocity>(entity);
        pos.x += vel.vx * dt;
        pos.y += vel.vy * dt;
    }
}

void RenderSystem(entt::registry& world) {
    auto view = world.view<Position, Sprite>();
    for (auto entity : view) {
        auto& pos = view.get<Position>(entity);
        auto& sprite = view.get<Sprite>(entity);

        Rectangle src = {
            static_cast<float>(sprite.frameIndex) * sprite.frameWidth,
            0,
            sprite.frameWidth,
            sprite.frameHeight
        };
        Rectangle dst = {
            pos.x - sprite.frameWidth  / 2.0f,
            pos.y - sprite.frameHeight / 2.0f,
            sprite.frameWidth,
            sprite.frameHeight
        };
        DrawTexturePro(*sprite.sheet, src, dst, { 0, 0 }, 0.0f, WHITE);
    }
}

void BoundarySystem(entt::registry& world, float canvasW, float canvasH) {
    auto view = world.view<Position, DespawnOutOfBounds>();

    // Copy the entities to a vector first so we can safely delete them
    // without messing up the EnTT view iterator
    std::vector<entt::entity> toDelete;

    for (auto entity : view) {
        auto& pos = view.get<Position>(entity);
        auto& bounds = view.get<DespawnOutOfBounds>(entity);

        if (pos.x < -bounds.padding || pos.x > canvasW + bounds.padding ||
            pos.y < -bounds.padding || pos.y > canvasH + bounds.padding) {
            toDelete.push_back(entity);
        }
    }

    for (auto entity : toDelete) {
        world.destroy(entity);
    }
}


void LifetimeSystem(entt::registry& world, float dt) {
    auto view = world.view<Lifetime>();

    std::vector<entt::entity> toDelete;

    for (auto entity : view) {
        auto& life = view.get<Lifetime>(entity);
        life.timer -= dt;

        if (life.timer <= 0.0f) {
            toDelete.push_back(entity);
        }
    }

    for (auto entity : toDelete) {
        world.destroy(entity);
    }
}

void PlayerSystem(entt::registry& world, float dt, float canvasW, float canvasH) {
    constexpr float playerSpeed = 300.0f;
    constexpr float playerFocusSpeed = 150.0f;

    auto view = world.view<PlayerTag, Position, Sprite>();

    for (auto entity : view) {
        // Get references to player's components
        auto& pos = view.get<Position>(entity);
        auto& sprite = view.get<Sprite>(entity);

        // Player movement
        float speed = IsKeyDown(KEY_LEFT_SHIFT) ? playerFocusSpeed : playerSpeed;

        if (IsKeyDown(KEY_RIGHT)) {
            pos.x += speed * dt;
            sprite.frameIndex = 3;
        }
        else if (IsKeyDown(KEY_LEFT)) {
            pos.x -= speed * dt;
            sprite.frameIndex = 2;
        }
        else {
            sprite.frameIndex = 0;
        }
        if (IsKeyDown(KEY_UP)) pos.y -= speed * dt;
        if (IsKeyDown(KEY_DOWN)) pos.y += speed * dt;

        // Clamp player inside canvas (boundary)
        pos.x = std::clamp(pos.x, sprite.frameWidth / 2.0f, canvasW - sprite.frameWidth / 2.0f);
        pos.y = std::clamp(pos.y, sprite.frameHeight / 2.0f, canvasH - sprite.frameHeight / 2.0f);
    }
}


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
    constexpr float frameWidth = 32.0f;
    constexpr float frameHeight = 48.0f;

    // Create world registry (ECS)
    entt::registry world;

    // Spawn player entity with components
    auto player = world.create();
    world.emplace<PlayerTag>(player);
    world.emplace<Position>(player, canvasWidth / 2.0f, canvasHeight / 2.0f);
    world.emplace<Velocity>(player, 0.0f, 0.0f);
    world.emplace<Hitbox>(player, 4.0f);
    world.emplace<Sprite>(player, &playerSheet, 0, frameWidth, frameHeight);

    // constexpr float playerBody = 16.0f;

    // Game loop
    while (!WindowShouldClose()) {
        float dt = GetFrameTime();

        PlayerSystem(world, dt, canvasWidth, canvasHeight);
        MovementSystem(world, dt);
        BoundarySystem(world, canvasWidth, canvasHeight);
        LifetimeSystem(world, dt);

        // Draw into the canvas
        BeginTextureMode(canvas);
            ClearBackground(PURPLE);

            RenderSystem(world);

            // Draw player hitbox
            auto& position = world.get<Position>(player);
            auto& hitbox = world.get<Hitbox>(player);
            DrawCircleV({ position.x, position.y }, hitbox.radius, GREEN);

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
    UnloadRenderTexture(canvas);
    CloseWindow();
    return 0;
}