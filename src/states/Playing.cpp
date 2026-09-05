//
// Created by lucianle1024 on 3/9/26.
//

#include "Playing.hpp"
#include "../systems/Collision.hpp"
#include "../systems/HUD.hpp"

void Playing::Enter() {
    // Initialize stuff
    script.Init(player, enemy_pool, enemy_bullet_pool);
    script.LoadStage("scripts/stages/stage0.lua");

    player.type = PlayerType::Player1;
    player.x = canvas_w / 2.0f;
    player.y = canvas_h - 80.0f;
    player.lives = 3;
    player.bombs = 3;
    player.score = 0;
}

void Playing::Update(float delta_t, StateManager& sm) {
    // Stuff happens
    UpdatePlayer(player, delta_t, canvas_w, canvas_h);

    if (IsKeyDown(KEY_Z) && player.shoot_cooldown <= 0.0f) {
        player.shoot_cooldown = 0.08f;
        PlayerShoot(player, player_bullet_pool);
    }

    UpdateEnemy(enemy_pool, delta_t, canvas_w, canvas_h);
    UpdateBullets(player_bullet_pool, delta_t, canvas_w, canvas_h);
    UpdateBullets(enemy_bullet_pool, delta_t, canvas_w, canvas_h);
    UpdateVFX(vfx_pool, delta_t);
    UpdateItem(item_pool, delta_t, canvas_h);

    CheckCollision(player, enemy_pool, player_bullet_pool, enemy_bullet_pool, vfx_pool, item_pool);

    script.Update();
}

void Playing::Draw() {
    // Display stuff
    Font custom_font = assets.GetFont("custom_font_0");

    Texture2D objects_sheet = assets.GetTexture("objects_sheet");
    Texture2D player_sheet = assets.GetTexture("player_sheet");
    Texture2D enemy_sheet = assets.GetTexture("enemy_sheet");
    Texture2D flash = assets.GetTexture("flash");

    DrawBullets(player_bullet_pool, objects_sheet, PlayerBulletSpriteTable, false);
    DrawPlayer(player, player_sheet, false);

    DrawEnemy(enemy_pool, enemy_sheet, flash, false);
    DrawBullets(enemy_bullet_pool, objects_sheet, EnemyBulletSpriteTable, false);

    DrawVFX(vfx_pool, objects_sheet, player_sheet);

    DrawItem(item_pool, objects_sheet, false);

    DrawHUD(player, custom_font);
}

void Playing::Exit() {
    // Unload stuff to free memory
    enemy_pool.count = 0;
    player_bullet_pool.count = 0;
    enemy_bullet_pool.count = 0;
    vfx_pool.count = 0;
    item_pool.count = 0;
}