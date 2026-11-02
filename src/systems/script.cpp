//
// Created by lucianle1024 on 5/9/26.
//

#include <iostream>
#include "script.h"

void Script::Init(
    Player& player,
    EnemyPool& enemyPool,
    BulletPool& enemyBulletPool,
    ItemPool& itemPool,
    Assets& assets,
    BG& bg,
    const GameSettings& gameSettings
) {
    stageRunner = sol::coroutine{};
    lua = sol::state{};
    lua.open_libraries(
        sol::lib::base,
        sol::lib::package,
        sol::lib::math,
        sol::lib::string, 
        sol::lib::coroutine,
        sol::lib::table
    );
    
    lua.set_function("spawn_enemy", [&enemyPool]
    (int type, int hp, float x, float y, float vx, float vy) -> int {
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

    lua.set_function("spawn_bullet", [&enemyBulletPool]
    (float x, float y, float vx, float vy, int frame, int type) {
        SpawnBullets(enemyBulletPool, x, y, vx, vy, frame, type);
    });

    lua.new_enum("ItemType",
        "Placeholder", ItemType::Placeholder,
        "Power", ItemType::Power,
        "Score", ItemType::Score
    );

    lua.set_function("spawn_item", [&itemPool](ItemType type, float x, float y) {
        SpawnItem(itemPool, type, x, y);
    });

    lua.set_function("play_sfx", [&assets](const std::string& name) {
        assets.PlaySFX(name);
    });

    lua.set_function("play_bgm", [&assets](const std::string& name) {
        assets.PlayBGM(name);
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

    lua.set_function("set_bg_script", [&bg, &assets]
    (const std::string& name, float speed, bool loop) {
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
}

void Script::OnEnemyDeath(int id, int enemyType, float x, float y) {
    // Safely attempt to get the Lua function
    sol::protected_function on_death= lua["on_enemy_death"];

    // Check if the function actually exists in the currently loaded Lua script
    if (on_death.valid()) {
        on_death(id, enemyType, x, y);
    }
}

void Script::LoadStage(const std::string& scriptName) {
    isStageFinished = false;
    sol::load_result script = lua.load_file(scriptName);
    stageRunner = script;
}

void Script::Update() {
    if (stageRunner.valid() && stageRunner.runnable()) {
        auto result = stageRunner();
        if (!result.valid()) {
            sol::error err = result;
            std::cout << "\n\n========================================\n";
            std::cout << "[CRITICAL LUA ERROR] " << err.what() << "\n";
            std::cout << "========================================\n\n";
        }
    }
}