//
// Created by lucianle1024 on 3/9/26.
//

#include "playing.hpp"
#include "../systems/collision.h"
#include "../systems/hud.h"
#include "../systems/config.h"
#include "../entities/shot.h"

void Playing::Reset() {
    ResetEnemyID();

    enemyPool.count = 0;
    playerBulletPool.count = 0;
    enemyBulletPool.count = 0;
    vfxPool.count = 0;
    itemPool.count = 0;

    bomb.active = false;

    player = Player();

    player.type = PlayerType::Player1;
    player.x = Config::CANVAS_W / 2.0f;
    player.y = Config::PLAYER_SPAWN_Y;
    player.lives = 1;
    player.power = 29;
    player.bombs = 3;
    player.shotType = ShotType::Forward;

    script.~Script();
    new (&script) Script();

    assets.StopBGM();

    script.Init(player, enemyPool, enemyBulletPool, itemPool, assets);
    script.LoadStage("scripts/stages/stage0.lua");
}

void Playing::Enter() {
    // Initialize stuff
    Reset();
    //assets.PlayBGM("stage1");
}

void Playing::Update(float dt, StateManager& sm) {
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
        ActivateBomb(bomb, BombType::Bomb1, player, enemyBulletPool);
    }

    UpdatePlayer(player, playerBulletPool, dt, Config::CANVAS_W, Config::CANVAS_H, assets);
    UpdateShot(player, dt);
    UpdateEnemy(enemyPool, dt, Config::CANVAS_W, Config::CANVAS_H);
    UpdateBullets(playerBulletPool, dt, Config::CANVAS_W, Config::CANVAS_H);
    UpdateBullets(enemyBulletPool, dt, Config::CANVAS_W, Config::CANVAS_H);
    UpdateVFX(vfxPool, dt);
    UpdateItem(itemPool, dt, Config::CANVAS_H);
    UpdateBomb(bomb, enemyPool, vfxPool, script, dt);

    CheckCollision(player, enemyPool, playerBulletPool,
                   enemyBulletPool, vfxPool, itemPool,
                   script, assets);

    script.Update();

}

void Playing::Draw() {
    // Display stuff
    Font customFont = assets.GetFont("custom_font_0");

    Texture2D objectsSheet = assets.GetTexture("objects_sheet");
    Texture2D playerSheet = assets.GetTexture("player_sheet");
    Texture2D enemySheet = assets.GetTexture("enemy_sheet");
    Texture2D flash = assets.GetTexture("flash");

    DrawBullets(playerBulletPool, objectsSheet, BulletOwner::Player, false);
    DrawPlayer(player, playerSheet, false);

    DrawEnemy(enemyPool, enemySheet, flash, false);
    DrawBullets(enemyBulletPool, objectsSheet, BulletOwner::Enemy, false);

    DrawVFX(vfxPool, objectsSheet, playerSheet);

    DrawBomb(bomb);

    DrawBullets(playerBulletPool, objectsSheet, BulletOwner::Player, false);
    DrawPlayer(player, playerSheet, false);
    DrawShot(player, objectsSheet);

    DrawItem(itemPool, objectsSheet, false);

    DrawHUD(player, customFont);
}

void Playing::Exit() {
    // Unload stuff to free memory
    enemyPool.count = 0;
    playerBulletPool.count = 0;
    enemyBulletPool.count = 0;
    vfxPool.count = 0;
    itemPool.count = 0;
}