//
// Created by lucianle1024 on 3/9/26.
//

#ifndef NEOLSTG_PLAYING_HPP
#define NEOLSTG_PLAYING_HPP

#ifndef NDEBUG
#include "../../systems/hotloader.h"
#endif

#include "raylib.h"
#include "../core/game_state.hpp"
#include "../../systems/assets.h"
#include "../../systems/script.h"
#include "../../entities/player.h"
#include "../../entities/bullets.h"
#include "../../entities/enemy.h"
#include "../../entities/vfx.h"
#include "../../entities/item.h"
#include "../../entities/bomb.h"
#include "../../systems/config.h"
#include "../../systems/score.h"
#include "../../systems/bg.h"
#include "../../systems/debug.h"
#include "../../systems/game_settings.h"

class Playing : public GameState {
private:
    Assets& assets;
    ScoreSystem& scoreSystem;
    Debug& debug;
    const GameSettings& gameSettings;

    Script script;

    Player player;
    EnemyPool enemyPool;
    BulletPool playerBulletPool;
    BulletPool enemyBulletPool;
    VFXPool vfxPool;
    ItemPool itemPool;
    Bomb bomb;
    Shot shot;
    BG bg;

    RenderTexture2D areaCanvas{};

    int currentStageIndex = 1;
    int stageFrames = 0;
    float stageTransitionTimer = 0.0f;
    bool transitioning = false;

#ifndef NDEBUG
    Hotloader hotloader;
#endif

    void ClearStageEntities();
    void LoadCurrentStage();
    void ClearAllPools();

public:
    Playing(Assets& a, ScoreSystem& s, Debug& d, const GameSettings& gs)
        : assets(a), scoreSystem(s), debug(d), gameSettings(gs) {
        areaCanvas = LoadRenderTexture(
            static_cast<int>(Config::AREA_W),
            static_cast<int>(Config::AREA_H)
        );

        playerBulletPool.owner = BulletOwner::Player;
        enemyBulletPool.owner = BulletOwner::Enemy;
    }

    ~Playing() override {
        UnloadRenderTexture(areaCanvas);
    }

    void Enter() override;
    void Update(float dt, StateManager& sm) override;
    void DrawOffscreen() override;
    void Draw() override;
    void Exit() override;
    void Reset() override;

    [[nodiscard]] int GetCurrentStage() const { return currentStageIndex; }
    [[nodiscard]] int GetStageFrames() const { return stageFrames; }
};

#endif //NEOLSTG_PLAYING_HPP
