//
// Created by lucianle1024 on 5/9/26.
//

#ifndef NEOLSTG_SCRIPT_HPP
#define NEOLSTG_SCRIPT_HPP

#include <sol/sol.hpp>
#include <string>
#include "../entities/Player.hpp"
#include "../entities/Enemy.hpp"
#include "../entities/Bullets.hpp"

class Script {
private:
    sol::state lua;
    sol::coroutine stage_runner;

public:
    void Init(Player& player, EnemyPool& enemy_pool, BulletPool& enemy_bullet_pool);

    void LoadStage(const std::string& script_name);

    void Update();
};

#endif //NEOLSTG_SCRIPT_HPP
