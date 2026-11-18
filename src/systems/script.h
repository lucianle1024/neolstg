//
// Created by lucianle1024 on 5/9/26.
//

#ifndef NEOLSTG_SCRIPT_H
#define NEOLSTG_SCRIPT_H

#include <sol/sol.hpp>
#include <string>
#include "game_settings.h"
#include "../entities/player.h"
#include "../entities/enemy.h"
#include "../entities/bullets.h"
#include "../entities/item.h"
#include "../systems/bg.h"

class Script {
private:
    sol::state lua;
    sol::coroutine stageRunner;
    bool isStageFinished = false;

public:
    void Init(
        Player& player,
        EnemyPool& enemyPool,
        BulletPool& enemyBulletPool,
        ItemPool& itemPool,
        Assets& assets,
        BG& bg,
        const GameSettings& gameSettings
    );
    void OnEnemyDeath(int id, float x, float y);
    void OnBossPhaseCleared(int id, int newPhase);
    void LoadStage(const std::string& scriptName);
    void Update();
    [[nodiscard]] bool IsStageFinished() const { return isStageFinished; }
};

#endif //NEOLSTG_SCRIPT_H
