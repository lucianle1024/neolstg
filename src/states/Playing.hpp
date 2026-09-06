//
// Created by lucianle1024 on 3/9/26.
//

#ifndef NEOLSTG_PLAYING_HPP
#define NEOLSTG_PLAYING_HPP
#include "GameState.hpp"
#include "../systems/Assets.hpp"
#include "../systems/Script.hpp"
#include "../entities/Player.hpp"
#include "../entities/Bullets.hpp"
#include "../entities/Enemy.hpp"
#include "../entities/VFX.hpp"
#include "../entities/Item.hpp"

class Playing : public GameState {
private:
    Assets& assets;
    Script script;

    Player player;
    EnemyPool enemy_pool;
    BulletPool player_bullet_pool;
    BulletPool enemy_bullet_pool;
    VFXPool vfx_pool;
    ItemPool item_pool;

    // Temporary, will refactor later
    float canvas_w = 640.0f;
    float canvas_h = 480.0f;

public:
    Playing(Assets& a) : assets(a) {}

    void Enter() override;
    void Update(float delta_t, StateManager& sm) override;
    void Draw() override;
    void Exit() override;
    void Reset() override;
};

#endif //NEOLSTG_PLAYING_HPP
