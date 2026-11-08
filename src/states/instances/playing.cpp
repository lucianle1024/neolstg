//
// Created by lucianle1024 on 3/9/26.
//

#include "playing.h"
#include "../core/game_manager.h"
#include "../core/state_shared.h"
#include "../../systems/collision.h"
#include "../../systems/hud.h"
#include "../../entities/shot.h"
#include <string>

using namespace Collision;
using namespace StateShared;

void Playing::ClearAllPools() {
    enemyPool.count = 0;
    playerBulletPool.count = 0;
    enemyBulletPool.count = 0;
    vfxPool.count = 0;
    itemPool.count = 0;
}

void Playing::ClearStageEntities() {
    ResetEnemyID();
    ClearAllPools();
    bomb.active = false;
}

void Playing::LoadCurrentStage() {
    ClearStageEntities();
    stageFrames = 0;

    UnloadBG(bg);

    std::string scriptPath = "scripts/stages/stage" + std::to_string(currentStageIndex) + ".lua";

    script.~Script();
    new (&script) Script();

    script.Init(player, enemyPool, enemyBulletPool, itemPool, assets, bg, gameSettings);
    script.LoadStage(scriptPath);

#ifndef NDEBUG
    hotloader.Watch(scriptPath);
#endif
}

void Playing::Reset() {
    currentStageIndex = 1;
    transitioning = false;
    stageTransitionTimer = 0.0f;

    // Reset Player Stats
    player = Player();
    player.type = PlayerType::Player1;
    player.x = Config::AREA_W / 2.0f;
    player.y = Config::PLAYER_SPAWN_Y;
    player.lives = gameSettings.liveStock;
    player.power = 39;
    player.bombs = gameSettings.bombStock;
    player.shotType = ShotType::Forward;

    assets.StopBGM();

    LoadCurrentStage();
}

void Playing::Enter() {
    // Initialize stuff
    Reset();
    //assets.PlayBGM("stage1");
}

void Playing::Update(float dt, GameManager& gm) {
    // Stuff happens
    if (IsKeyPressed(KEY_ESCAPE)) {
        if (subState == PlaySubState::Active) {
            subState = PlaySubState::Paused;
            pauseSelectedIndex = 0;
            return;
        }
        else {
            subState = PlaySubState::Active;
            return;
        }
    }

    if (subState == PlaySubState::Paused) {
        UpdatePause(gm);
        return;
    }

    debug.hit = false;

#ifndef NDEBUG
    if (IsKeyPressed(KEY_F5) || hotloader.HasChanged(dt)) {
        LoadCurrentStage();
    }
#endif

    UpdatePlayer(player, playerBulletPool, dt, Config::AREA_W, Config::AREA_H, assets);
    UpdateShot(player, dt);

    CheckCollision(
        player,
        enemyPool,
        playerBulletPool,
        enemyBulletPool,
        vfxPool,
        itemPool,
        script,
        assets,
        debug
    );

    if (debug.pause) return;

    stageFrames++;

    if (player.lives < 0) {
        scoreSystem.SubmitRecord(
            "Player",
            player.score,
            "Stage " + std::to_string(currentStageIndex)
        );
        gm.RequestMode(GameMode::GameOver);
        return;
    }

    if (IsKeyPressed(KEY_X) && player.bombs > 0 && !bomb.active) {
        player.bombs--;
        ActivateBomb(bomb, BombType::Bomb1, player, enemyBulletPool);
    }

    if (transitioning) {
        stageTransitionTimer -= dt;
        if (stageTransitionTimer <= 0.0f) {
            currentStageIndex++;
            transitioning = false;
            LoadCurrentStage();
        }
    }
    else if (script.IsStageFinished()) {
        transitioning = true;
        stageTransitionTimer = 3.0f;
    }

    UpdateEnemy(enemyPool, dt, Config::AREA_W, Config::AREA_H);
    UpdateBullets(
        playerBulletPool, dt,
        Config::AREA_W, Config::AREA_H,
        player.x, player.y,
        assets
    );
    UpdateBullets(
        enemyBulletPool, dt,
        Config::AREA_W, Config::AREA_H,
        player.x, player.y,
        assets
    );
    UpdateVFX(vfxPool, dt);
    UpdateItem(itemPool, dt, Config::AREA_H);
    UpdateBomb(bomb, enemyPool, vfxPool, script, dt);
    UpdateBG(bg, dt);

    assets.UpdateSFX(dt);

    scoreSystem.CheckHighScore(player.score);

    script.Update();
}

void Playing::UpdatePause(GameManager &gm) {
    UpdateSelection(pauseSelectedIndex, pauseOptions.size(), assets);

    if (IsKeyPressed(KEY_Z)) {
        if (pauseSelectedIndex == 0) {
            // Resume
            subState = PlaySubState::Active;
        }
        else if (pauseSelectedIndex == 1) {
            // Restart
            Reset();
            subState = PlaySubState::Active;
        }
        else if (pauseSelectedIndex == 2) {
            // Quit to Menu
            subState = PlaySubState::Active;
            gm.RequestMode(GameMode::Menu);
        }
    }
}

void Playing::DrawOffscreen() {
    Texture2D objectsSheet = assets.GetTexture("objects_sheet");
    Texture2D playerSheet = assets.GetTexture("player_sheet");
    Texture2D enemySheet = assets.GetTexture("enemy_sheet");
    Texture2D flash = assets.GetTexture("flash");

    BeginTextureMode(areaCanvas);
        ClearBackground(DARKGRAY);

        DrawBG(bg);

        DrawBomb(bomb);

        DrawBullets(playerBulletPool, objectsSheet, BulletOwner::Player);
        DrawPlayer(player, playerSheet);
        DrawShot(player, objectsSheet);


        DrawEnemy(enemyPool, enemySheet, flash);
        DrawBullets(enemyBulletPool, objectsSheet, BulletOwner::Enemy);
        DrawVFX(vfxPool, objectsSheet, playerSheet);

        DrawItem(itemPool, objectsSheet);

        if (debug.active) {
            DrawEnemyHitbox(enemyPool);
            DrawPlayerHitbox(player);
            DrawBulletsHitbox(enemyBulletPool);
            DrawBulletsHitbox(playerBulletPool);
            DrawItemHitbox(itemPool);
        }
    EndTextureMode();
}

void Playing::Draw() {
    // Display stuff
    //Font customFont = assets.GetFont("custom_font_0");

    Texture2D charsSheet = assets.GetTexture("chars_sheet");

    Rectangle src = {
        .x = 0.0f,
        .y = 0.0f,
        .width = static_cast<float>(areaCanvas.texture.width),
        .height = -static_cast<float>(areaCanvas.texture.height)
    };

    Rectangle dst = {
        .x = Config::AREA_OFFSET_X,
        .y = Config::AREA_OFFSET_Y,
        .width = static_cast<float>(areaCanvas.texture.width),
        .height = static_cast<float>(areaCanvas.texture.height)
    };

    DrawTexturePro(areaCanvas.texture, src, dst, {0, 0}, 0.0f, WHITE);

    DrawHUD(player, charsSheet, scoreSystem.highScore);

    DrawDebugHUDPlaying(
        assets,
        debug,
        currentStageIndex,
        stageFrames,
        bg,
        enemyPool,
        enemyBulletPool,
        player
    );

    if (subState == PlaySubState::Paused) {
        DrawPause();
    }
}

void Playing::DrawPause() {
    Font customFont = assets.GetFont("custom_font_0");
    std::string title = "PAUSE";
    auto titleColor = WHITE;
    float centerX = Config::AREA_OFFSET_X + (Config::AREA_W / 2.0f);
    float columnX = -1.0f;
    float titleX = -1.0f;
    float titleY = 150.0f;
    float optionStartY = 200.0f;
    float itemSpacing = 32.0f;
    float titleFontSize = 16.0f;
    float optionFontSize = 16.0f;

    DrawOption(
        customFont,
        title,
        titleColor,
        pauseOptions,
        pauseSelectedIndex,
        centerX,
        columnX,
        titleX,
        titleY,
        optionStartY,
        itemSpacing,
        titleFontSize,
        optionFontSize
    );
}

void Playing::Exit() {
    // Unload stuff to free memory
    UnloadBG(bg);
    ClearAllPools();
    assets.StopBGM();
}