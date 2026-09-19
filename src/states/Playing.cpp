//
// Created by lucianle1024 on 3/9/26.
//

#include "Playing.hpp"
#include "../systems/Collision.hpp"
#include "../systems/HUD.hpp"
#include "../systems/Config.hpp"
#include "../entities/shot.h"

void Playing::Reset() {
    enemy_pool.count = 0;
    player_bullet_pool.count = 0;
    enemy_bullet_pool.count = 0;
    vfx_pool.count = 0;
    item_pool.count = 0;

    player.type = PlayerType::Player1;
    player.x = Config::canvas_w / 2.0f;
    player.y = Config::player_spawn_y;
    player.lives = 1;
    player.power = 29;
    player.bombs = 3;
    player.score = 0;
    player.shotType = ShotType::Forward;

    script.Init(player, enemy_pool, enemy_bullet_pool, item_pool);
    script.LoadStage("scripts/stages/stage0.lua");
}

void Playing::Enter() {
    // Initialize stuff
    Reset();
}

void Playing::Update(float delta_t, StateManager& sm) {
    // Stuff happens
    if (player.lives < 0) {
        sm.SwitchState(sm.game_over);
        return;
    }

    if (IsKeyPressed(KEY_ESCAPE)) {
        sm.PushState(sm.pause);
        return;
    }

    if (IsKeyPressed(KEY_X) && player.bombs > 0 && !bomb.active) {
        player.bombs--;
        ActivateBomb(bomb, BombType::Bomb1, player, enemy_bullet_pool);
    }

    UpdatePlayer(player, player_bullet_pool, delta_t, Config::canvas_w, Config::canvas_h);
    UpdateShot(player, delta_t);
    UpdateEnemy(enemy_pool, delta_t, Config::canvas_w, Config::canvas_h);
    UpdateBullets(player_bullet_pool, delta_t, Config::canvas_w, Config::canvas_h);
    UpdateBullets(enemy_bullet_pool, delta_t, Config::canvas_w, Config::canvas_h);
    UpdateVFX(vfx_pool, delta_t);
    UpdateItem(item_pool, delta_t, Config::canvas_h);
    UpdateBomb(bomb, enemy_pool, vfx_pool, script, delta_t);

    CheckCollision(player, enemy_pool, player_bullet_pool,
                enemy_bullet_pool, vfx_pool, item_pool,
                script);

    script.Update();

}

void Playing::Draw() {
    // Display stuff
    Font custom_font = assets.GetFont("custom_font_0");

    Texture2D objects_sheet = assets.GetTexture("objects_sheet");
    Texture2D player_sheet = assets.GetTexture("player_sheet");
    Texture2D enemy_sheet = assets.GetTexture("enemy_sheet");
    Texture2D flash = assets.GetTexture("flash");

    DrawBullets(player_bullet_pool, objects_sheet, BulletOwner::Player, false);
    DrawPlayer(player, player_sheet, false);

    DrawEnemy(enemy_pool, enemy_sheet, flash, false);
    DrawBullets(enemy_bullet_pool, objects_sheet, BulletOwner::Enemy, false);

    DrawVFX(vfx_pool, objects_sheet, player_sheet);

    DrawBomb(bomb);

    DrawBullets(player_bullet_pool, objects_sheet, BulletOwner::Player, false);
    DrawPlayer(player, player_sheet, false);
    DrawShot(player, objects_sheet);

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