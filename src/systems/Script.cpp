//
// Created by lucianle1024 on 5/9/26.
//

#include <iostream>
#include "Script.hpp"

void Script::Init(Player& player, EnemyPool& enemy_pool, BulletPool& enemy_bullet_pool, ItemPool& item_pool) {
    stage_runner = sol::coroutine{};
    lua = sol::state{};
    lua.open_libraries(sol::lib::base, sol::lib::math, sol::lib::string, sol::lib::coroutine, sol::lib::table);
    
    lua.set_function("spawn_enemy", [&enemy_pool](int type, int hp, float x, float y, float vx, float vy) -> int {
        auto e_type = static_cast<EnemyType>(type);
        return enemy_pool.SpawnEnemy(e_type, hp, x, y, vx, vy);
    });

    lua.set_function("get_enemy_pos", [&enemy_pool](int id) -> std::tuple<float, float> {
        for (int i = 0; i < enemy_pool.count; i++) {
            const auto& e = enemy_pool.enemies[i];
            if (e.id == id && e.alive) {
                return {e.x, e.y};
            }
        }
        // If enemy is dead or off-screen, return a dummy position off-screen
        return {-1000.0f, -1000.0f};
    });

    lua.set_function("set_enemy_pos", [&enemy_pool](int id, float x, float y) {
        for (int i = 0; i < enemy_pool.count; i++) {
            auto& e = enemy_pool.enemies[i];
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

    lua.set_function("spawn_bullet", [&enemy_bullet_pool](float x, float y, float vx, float vy, float radius, int frame, int type) {
        enemy_bullet_pool.SpawnBullets(x, y, vx, vy, radius, frame, type);
    });

    lua.new_enum("ItemType",
        "Placeholder", ItemType::Placeholder,
        "Power", ItemType::Power,
        "Score", ItemType::Score
    );

    lua.set_function("spawn_item", [&item_pool](ItemType type, float x, float y) {
        item_pool.SpawnItem(type, x, y);
    });
}

void Script::OnEnemyDeath(int id, int enemy_type, float x, float y) {
    // Safely attempt to get the Lua function
    sol::protected_function on_death= lua["on_enemy_death"];

    // Check if the function actually exists in the currently loaded Lua script
    if (on_death.valid()) {
        on_death(id, enemy_type, x, y);
    }
}

void Script::LoadStage(const std::string& script_name) {
    sol::load_result script = lua.load_file(script_name);
    stage_runner = script;
}

void Script::Update() {
    if (stage_runner.valid() && stage_runner.runnable()) {
        auto result = stage_runner();
        if (!result.valid()) {
            sol::error err = result;
            std::cout << "\n\n========================================\n";
            std::cout << "[CRITICAL LUA ERROR] " << err.what() << "\n";
            std::cout << "========================================\n\n";
        }
    }
}