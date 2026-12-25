//
// Created by lucianle1024 on 5/9/26.
//

#include <iostream>
#include "script.h"
#include "assets.h"
#include "config.h"
#include "../entities/enemy.h"

void Script::Init(
    Player& player,
    EnemyPool& enemyPool,
    BulletPool& enemyBulletPool,
    ItemPool& itemPool,
    Assets& assets,
    BG& bg,
    const GameSettings& gameSettings
) {
    event = sol::table{};
    lua = sol::state{};
    lua.open_libraries(
        sol::lib::base,
        sol::lib::package,
        sol::lib::math,
        sol::lib::string, 
        sol::lib::coroutine,
        sol::lib::table
    );
    
    lua.set_function("spawn_enemy", [&enemyPool](
        int type, int hp, float x, float y, float vx, float vy
    ) -> int {
        auto eType = static_cast<EnemyType>(type);
        return SpawnEnemy(enemyPool, eType, hp, x, y, vx, vy);
    });

    lua.set_function("get_enemy_pos", [&enemyPool](int id) -> std::tuple<float, float> {
        for (int i = 0; i < enemyPool.count; i++) {
            const auto& e = enemyPool.enemies[i];
            if (e.id == id && e.alive) {
                return {e.x, e.y};
            }
        }
        // If enemy is dead or off-screen, return a dummy position off-screen
        return {-1000.0f, -1000.0f};
    });

    lua.set_function("set_enemy_pos", [&enemyPool](int id, float x, float y) {
        for (int i = 0; i < enemyPool.count; i++) {
            auto& e = enemyPool.enemies[i];
            if (e.id == id && e.alive) {
                e.x = x;
                e.y = y;

                // Kill C++ momentum so Lua has full control
                e.vx = 0.0f;
                e.vy = 0.0f;
                return;
            }
        }
    });

    lua.set_function("get_player_pos", [&player]() -> std::tuple<float, float> {
        return {player.x, player.y};
    });

    lua.set_function("spawn_bullet", [&enemyBulletPool](
        float x, float y, float vx, float vy, int frame, int type,
        sol::optional<sol::table> changeTable
    ) {
        if (!changeTable.has_value() || changeTable->empty()) {
            SpawnBullets(enemyBulletPool, x, y, vx, vy, frame, type);
            return;
        }

        std::vector<BulletStep> steps;
        const sol::table& t = changeTable.value();

        for (size_t s = 1; s <= t.size(); ++s) {
            sol::table sTable = t[s];
            BulletStep step = {
                .delay = sTable.get_or("delay", -1.0f),
                .newSpeed = sTable.get_or("speed", -1.0f),
                .newAngle = sTable.get_or("angle", 0.0f),
                .angleMode = static_cast<AngleChangeMode>(sTable.get_or("angle_mode", 0)),
                .newFrame = sTable.get_or("frame", -1),
                .newType = sTable.get_or("type", -1),
                .duration = sTable.get_or("duration", 0.0f),
                .sfx = sTable.get_or<std::string>("sfx", ""),
                .sfxCooldown = sTable.get_or("sfx_cooldown", 0.25f)
            };
            steps.push_back(step);
        }

        SpawnBullets(enemyBulletPool, x, y, vx, vy, frame, type, steps);
    });

    lua.new_enum("ItemType",
        "Placeholder", ItemType::Placeholder,
        "Power", ItemType::Power,
        "Score", ItemType::Score
    );

    lua.set_function("spawn_item", [&itemPool](
        ItemType type, float x, float y
    ) {
        SpawnItem(itemPool, type, x, y);
    });

    lua.set_function("play_sfx", [&assets](
        const std::string& name, sol::optional<float> cooldown
    ) {
        assets.PlaySFX(name, cooldown.value_or(0.0f));
    });

    lua.set_function("play_bgm", [&assets](const std::string& name, float start) {
        assets.PlayBGM(name, start);
    });

    lua.set_function("stop_bgm", [&assets]() {
        assets.StopBGM();
    });

    lua.set_function("finish_stage", [this]() {
        isStageFinished = true;
    });

    lua.set_function("is_enemy_alive", [&enemyPool](int id) -> bool {
        for (int i = 0; i < enemyPool.count; i++) {
            if (enemyPool.enemies[i].id == id && enemyPool.enemies[i].alive) {
                return true;
            }
        }
        return false; // Not found or already dead
    });

    lua.set_function("set_bg", [&bg, &assets](
        const std::string& name, float speed, bool loop
    ) {
        LoadBG(bg, name, assets.GetTexture(name), speed, loop);
    });

    lua.set_function("set_bg_speed", [&bg](float speed) {
        bg.scrollSpeed = speed;
    });

    lua.set_function("clear_enemy_bullets", [&enemyBulletPool]() {
        ClearBullets(enemyBulletPool);
    });

    lua.new_enum("Difficulty",
        "Easy", Difficulty::Easy,
        "Normal", Difficulty::Normal,
        "Hard", Difficulty::Hard,
        "Lunatic", Difficulty::Lunatic
    );
    
    lua.set_function("get_difficulty", [&gameSettings]() {
        return gameSettings.difficulty;
    });

    lua.set_function("set_boss_phase", [&enemyPool](
        int id, const sol::table& phaseTable
    ) -> bool {
        int phaseHP[MAX_BOSS_PHASES] = {};
        int phaseCount = static_cast<int>(phaseTable.size());

        if (phaseCount <= 0 || phaseCount > MAX_BOSS_PHASES) return false;

        for (int i = 0; i < phaseCount; i++) {
            phaseHP[i] = phaseTable.get_or(i + 1, 0);
        }

        for (int i = 0; i < enemyPool.count; i++) {
            Enemy& enemy = enemyPool.enemies[i];

            if (enemy.id == id && enemy.alive) {
                return ConfigureBoss(
                    enemy,
                    std::span<const int>(phaseHP, phaseCount)
                );
            }
        }

        return false;
    });

    lua.set_function("get_boss_phase", [&enemyPool](int id) -> int {
        for (int i = 0; i < enemyPool.count; i++) {
            const Enemy& enemy = enemyPool.enemies[i];

            if (enemy.id == id && enemy.alive && enemy.boss.active) {
                return enemy.boss.phaseIndex + 1;
            }
        }

        return 0;
    });

    lua.set_function("finish_boss_transition", [&enemyPool](int id) {
        for (int i = 0; i < enemyPool.count; i++) {
            Enemy& enemy = enemyPool.enemies[i];

            if (enemy.id == id && enemy.alive && enemy.boss.active) {
                enemy.boss.transitioning = false;
                return;
            }
        }
    });

    lua.set_function("get_area_info", []() -> std::tuple<float, float> {
        return {Config::AREA_W, Config::AREA_H};
    });

    event = lua.safe_script("return require('scripts.core.event')");
}

void Script::OnEnemyDeath(int id, float x, float y) {
    // Safely attempt to get the Lua function
    sol::protected_function on_death= lua["on_enemy_death"];

    // Check if the function actually exists in the currently loaded Lua script
    if (on_death.valid()) {
        on_death(id, x, y);
    }
}

void Script::OnBossPhaseCleared(int id, int newPhase) {
    sol::protected_function on_phase_cleared = lua["on_boss_phase_cleared"];

    if (on_phase_cleared.valid()) {
        on_phase_cleared(id, newPhase);
    }
}

void Script::LoadStage(const std::string& scriptName) {
    isStageFinished = false;

    sol::load_result chunk = lua.load_file(scriptName);
    if (!chunk.valid()) {
        sol::error err = chunk;
        std::cout << "[LUA LOAD ERROR] " << err.what() << "\n";
        return;
    }

    sol::protected_function reset = event["reset"];
    sol::protected_function start = event["start"];

    auto resetResult = reset();
    auto startResult = start(sol::function(chunk));

    if (!resetResult.valid() || !startResult.valid()) {
        sol::error err = !resetResult.valid() ? resetResult : startResult;
        std::cout << "[LUA START ERROR] " << err.what() << "\n";
    }

}

void Script::Update() {
    sol::protected_function tick = event["tick"];
    auto result = tick();
    if (!result.valid()) {
        sol::error err = result;
        std::cout << "[CRITICAL LUA ERROR] " << err.what() << "\n";
    }
}