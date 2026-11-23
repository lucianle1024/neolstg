//
// Created by lucianle1024 on 3/9/26.
//

#ifndef NEOLSTG_PLAYING_HPP
#define NEOLSTG_PLAYING_HPP

#ifndef NDEBUG
#include "../../systems/hotloader.h"
#endif

#include "raylib.h"
#include <vector>
#include <string>
#include "../../systems/assets.h"
#include "../../systems/script.h"
#include "../../systems/config.h"
#include "../../systems/score.h"
#include "../../systems/bg.h"
#include "../../systems/debug.h"
#include "../../systems/game_settings.h"
#include "../../entities/player.h"
#include "../../entities/bullets.h"
#include "../../entities/enemy.h"
#include "../../entities/vfx.h"
#include "../../entities/item.h"
#include "../../entities/bomb.h"
#include "../../entity_data/shot_data.h"

class GameManager;

enum class PlaySubState {
    Active,
    Paused,
    StageClear
};

class Playing {
private:
#ifndef NDEBUG
    Hotloader hotloader;
#endif

    Assets& assets;
    ScoreSystem& scoreSystem;
    Debug& debug;
    const GameSettings& gameSettings;

    ShotType selectedType = ShotType::Homing;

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

    PlaySubState subState = PlaySubState::Active;
    std::vector<std::string> pauseOptions = {
        "Resume",
        "Restart",
        "Quit to Menu"
    };
    int pauseSelectedIndex = 0;

    static constexpr int MAX_STAGES = 2;
    struct StageBonus {
        int stageClearBonus = 0;
        int lifeBonus = 0;
        int bombBonus = 0;
        int totalBonus = 0;
    };
    StageBonus stageBonus;
    float stageClearTimer = 0.0f;
    float stageClearDelay = 0.0f;
    float stageTransTimer = 0.0f;
    bool isTrans = false;

    void StartStageClear();
    void UpdateStageClear(float dt, GameManager& gm);
    void DrawStageClear();

    void UpdatePause(GameManager& gm);
    void DrawPause();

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

    ~Playing() {
        UnloadRenderTexture(areaCanvas);
    }

    void Enter();
    void UpdateEntities(float dt);
    void Update(float dt, GameManager& gm);
    void DrawOffscreen();
    void Draw();
    void Exit();
    void Reset();

    void SetShotType(ShotType type) { selectedType = type; }
    [[nodiscard]] int GetCurrentStage() const { return currentStageIndex; }
    [[nodiscard]] int GetStageFrames() const { return stageFrames; }
};

#endif //NEOLSTG_PLAYING_HPP
