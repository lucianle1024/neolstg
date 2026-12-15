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

namespace {
    constexpr int SCORE_DISPLAY_STEP = 500;
    constexpr float SCORE_STEP_INTERVAL = 1.0f / 60.0f;

    void UpdateDisplayedScore(Player& player, float dt) {
        if (player.displayedScore >= player.score) {
            player.displayedScore = player.score;
            player.scoreDisplayTimer = 0.0f;
            return;
        }

        player.scoreDisplayTimer += dt;

        while (player.scoreDisplayTimer >= SCORE_STEP_INTERVAL &&
               player.displayedScore < player.score) {
            int remainingScore = player.score - player.displayedScore;

            player.displayedScore += std::min(SCORE_DISPLAY_STEP, remainingScore);
            player.scoreDisplayTimer -= SCORE_STEP_INTERVAL;
        }
    }
}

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
    subState = PlaySubState::Active;
    isTrans = false;
    stageTransTimer = 0.0f;

    // Reset Player Stats
    player = Player();
    player.type = PlayerType::Player1;
    player.x = Config::AREA_W / 2.0f;
    player.y = Config::PLAYER_SPAWN_Y;
    player.lives = gameSettings.liveStock;
    player.power = 50;
    player.bombs = gameSettings.bombStock;
    player.startBombs = gameSettings.bombStock;
    player.shotType = selectedType;

    assets.StopBGM();

    LoadCurrentStage();
}

void Playing::Enter() {
    // Initialize stuff
    Reset();
    //assets.PlayBGM("stage1");
}

void Playing::UpdateEntities(float dt) {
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

    UpdateDisplayedScore(player, dt);

    UpdateEnemy(enemyPool, dt, Config::AREA_W, Config::AREA_H);
    UpdateBullets(
        playerBulletPool, dt,
        Config::AREA_W, Config::AREA_H,
        player.x, player.y,
        assets,
        &enemyPool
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
}

void Playing::Update(float dt, GameManager& gm) {
    // Stuff happens
    if (IsKeyPressed(KEY_ESCAPE) && subState != PlaySubState::StageClear) {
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

    if (subState == PlaySubState::StageClear) {
        UpdateStageClear(dt, gm);
        return;
    }

    debug.hit = false;

#ifndef NDEBUG
    if (IsKeyPressed(KEY_F5) || hotloader.HasChanged(dt)) {
        LoadCurrentStage();
    }
#endif

    stageFrames++;

    if (player.lives < 0) {
        scoreSystem.SubmitRecord(
            "Player",
            player.score,
            "Stage " + std::to_string(currentStageIndex),
            GetShotTypeName(player.shotType)
        );
        gm.RequestMode(GameMode::GameOver);
        return;
    }

    if (IsKeyPressed(KEY_X) && player.bombs > 0 && !bomb.active) {
        player.bombs--;
        ActivateBomb(bomb, BombType::Bomb1, player, enemyBulletPool);
    }

    if (script.IsStageFinished()) {
        StartStageClear();
        return;
    }

    UpdateEntities(dt);
    scoreSystem.CheckHighScore(player.score);

    if (!debug.pause) {
        script.Update();

        if (bomb.active && GetBombTemplate(static_cast<int>(bomb.type)).clearBullets) {
            ClearBullets(enemyBulletPool);
        }
    }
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
        DrawEnemy(enemyPool, enemySheet, flash);
        DrawBomb(bomb);
        DrawPlayer(player, playerSheet);
        DrawShot(player, objectsSheet);
        DrawBullets(enemyBulletPool, objectsSheet, BulletOwner::Enemy);
        DrawVFX(vfxPool, objectsSheet, playerSheet);
        DrawBullets(playerBulletPool, objectsSheet, BulletOwner::Player);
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
    else if (subState == PlaySubState::StageClear) {
        DrawStageClear();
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

void Playing::StartStageClear() {
    subState = PlaySubState::StageClear;
    stageClearDelay = 2.0f;
    stageClearTimer = 60.0f; // Auto-advances if Z isn't pressed

    // Clear bullets and protect player
    ClearBullets(enemyBulletPool);
    player.invincible = true;
    player.invTimer = 999.0f;

    // Calculate bonuses
    if (currentStageIndex >= MAX_STAGES) {
        // All clear bonus
        stageBonus.stageClearBonus = 5000000;
        stageBonus.lifeBonus = std::max(0, player.lives) * 200000;
        stageBonus.bombBonus = std::max(0, player.bombs) * 100000;
    }
    else {
        // Per stage bonus
        stageBonus.stageClearBonus = currentStageIndex * 100000;
        stageBonus.lifeBonus = std::max(0, player.lives) * 50000;
        stageBonus.bombBonus = std::max(0, player.bombs) * 25000;
    }
    stageBonus.totalBonus = stageBonus.stageClearBonus + stageBonus.lifeBonus + stageBonus.bombBonus;

    // Award bonus to player score
    player.score += stageBonus.totalBonus;
    scoreSystem.CheckHighScore(player.score);
}

void Playing::UpdateStageClear(float dt, GameManager& gm) {
    UpdateEntities(dt);

    if (stageClearDelay > 0.0f) {
        stageClearDelay -= dt;
        return;
    }

    if (isTrans) {
        stageTransTimer -= dt;
        if (stageTransTimer <= 0.0f) {
            isTrans = false;

            if (currentStageIndex >= MAX_STAGES) {
                scoreSystem.SubmitRecord(
                    "Player",
                    player.score,
                    "ALL CLEAR",
                    GetShotTypeName(player.shotType)
                );
                gm.RequestMode(GameMode::Scoreboard);
            }
            else {
                currentStageIndex++;
                subState = PlaySubState::Active;
                LoadCurrentStage();
            }
        }
        return;
    }

    stageClearTimer -= dt;
    if (stageClearTimer <= 0.0f || IsKeyPressed(KEY_Z)) {
        assets.PlaySFX("ok");
        isTrans = true;
        stageTransTimer = 1.0f;
    }
}

void Playing::DrawStageClear() {
    if (stageClearDelay > 0.0f || stageTransTimer > 0.0) return;

    Font font = assets.GetFont("custom_font_0");
    float centerX = Config::AREA_OFFSET_X + (Config::AREA_W / 2.0f);
    float startY = 120.0f;
    float fontSize = 16.0f;
    float spacing = 1.0f;

    // Title banner
    std::string title = (currentStageIndex >= MAX_STAGES) ? "All Clear" : "Stage Clear";
    Vector2 titleSize = MeasureTextEx(font, title.c_str(), fontSize, spacing);
    DrawTextEx(font, title.c_str(), {centerX - titleSize.x / 2.0f, startY}, fontSize,
    spacing, GOLD);

    const float colLabel = Config::AREA_OFFSET_X + 50.0f;
    const float colValue = Config::AREA_OFFSET_X + 250.0f;

    const float rowStartY = startY + 42.0f;
    const float rowSpacing = 24.0f;

    float r0 = rowStartY;
    DrawTextEx(
        font,
        "Stage Clear Bonus",
        { colLabel, r0 },
        fontSize,
        spacing,
        WHITE
    );
    DrawTextEx(
        font,
        TextFormat("%d", stageBonus.stageClearBonus),
        { colValue, r0 },
        fontSize,
        spacing,
        WHITE
    );

    float r1 = rowStartY + rowSpacing;
    DrawTextEx(
        font,
        "Player Bonus",
        { colLabel, r1 },
        fontSize,
        spacing,
        WHITE
    );
    DrawTextEx(
        font,
        TextFormat("%d", stageBonus.lifeBonus),
        { colValue, r1 },
        fontSize,
        spacing,
        WHITE
    );

    float r2 = rowStartY + rowSpacing * 2.0f;
    DrawTextEx(
        font,
        "Bomb Bonus",
        { colLabel, r2 },
        fontSize,
        spacing,
        WHITE
    );
    DrawTextEx(
        font,
        TextFormat("%d", stageBonus.bombBonus),
        { colValue, r2 },
        fontSize,
        spacing,
        WHITE
    );

    float r3 = rowStartY + rowSpacing * 3.0f;
    DrawTextEx(
        font,
        "TOTAL BONUS",
        { colLabel, r3 },
        fontSize,
        spacing,
        YELLOW
    );
    DrawTextEx(
        font,
        TextFormat("%d", stageBonus.totalBonus),
        { colValue, r3 },
        fontSize,
        spacing,
        YELLOW
    );
}

void Playing::Exit() {
    // Unload stuff to free memory
    UnloadBG(bg);
    ClearAllPools();
    assets.StopBGM();
}