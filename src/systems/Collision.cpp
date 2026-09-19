//
// Created by lucianle1024 on 4/9/26.
//

#include "Collision.hpp"

bool CheckCircleCollision(float x1, float y1, float r1, float x2, float y2, float r2) {
    float dx = x2 - x1;
    float dy = y2 - y1;
    float dist_sq = dx * dx + dy * dy;
    float rad_sum = r1 + r2;

    return dist_sq < rad_sum * rad_sum;
}

void CheckCollision(Player& player, EnemyPool& enemy_pool,
                    BulletPool& player_bullet_pool, BulletPool& enemy_bullet_pool,
                    VFXPool& vfx_pool, ItemPool& item_pool, Script& script) {
    // Player Bullets vs Enemies
    for (int b = player_bullet_pool.count - 1; b >= 0; b--) {
        bool bullet_hit = false;

        for (int i = 0; i < enemy_pool.count; i++) {
            auto& e = enemy_pool.enemies[i];

            if (!e.alive) continue;

            // Look up the hitbox radius for this enemy type
            const auto& enemy_in_array = GetEnemyTemplate(static_cast<int>(e.type));
            float enemy_r = enemy_in_array.hitbox_r;

            if (CheckCircleCollision(player_bullet_pool.x[b], player_bullet_pool.y[b], player_bullet_pool.radius[b],
                                     e.x, e.y, enemy_r)) {
                // Enemy takes damage
                const auto& bullet_stats = GetPlayerBulletSprite(player_bullet_pool.type[b]);
                e.current_hp -= bullet_stats.damage;
                e.flash_timer = 0.05f;
                vfx_pool.SpawnVFX(VFXType::EnemyHit, player_bullet_pool.x[b], player_bullet_pool.y[b]);

                if (e.current_hp <= 0) {
                    e.alive = false;
                    vfx_pool.SpawnVFX(VFXType::EnemyDead, e.x, e.y);
                    script.OnEnemyDeath(e.id, static_cast<int>(e.type), e.x, e.y);
                }

                bullet_hit = true;
                break; // Bullet is destroyed, stop checking it against other enemies
            }
        }

        if (bullet_hit) {
            player_bullet_pool.RemoveBullets(b); // Swap-and-pop the bullet
        }
    }

    // Enemy Bullets vs Player
    if (!player.invincible) {
        for (int b = enemy_bullet_pool.count - 1; b >= 0; b--) {
            const auto& player_in_array= GetPlayerTemplate(static_cast<int>(player.type));
            float player_r = player_in_array.hitbox_r;

            if (CheckCircleCollision(enemy_bullet_pool.x[b], enemy_bullet_pool.y[b], enemy_bullet_pool.radius[b],
                                     player.x, player.y, player_r)) {
                player.lives -= 1;
                enemy_bullet_pool.RemoveBullets(b);

                if (player.lives >= 0) {
                    vfx_pool.SpawnVFX(VFXType::PlayerDead, player.x, player.y);

                    // Clear enemy bullets when player dies
                    enemy_bullet_pool.count = 0;

                    player.death_timer = 0.5f;
                    player.invincible = true;
                }
                break; // Stop checking when player is invincible
            }
        }
    }

    // Player vs Enemy
    if (!player.invincible) {
        for (int i = 0; i < enemy_pool.count; i++) {
            auto& e = enemy_pool.enemies[i];

            if (!e.alive) continue;

            const auto& enemy_in_array = GetEnemyTemplate(static_cast<int>(e.type));
            float enemy_r = enemy_in_array.hitbox_r;

            const auto& player_in_array = GetPlayerTemplate(static_cast<int>(player.type));
            float player_r = player_in_array.hitbox_r;

            if (CheckCircleCollision(e.x, e.y, enemy_r,
                                     player.x, player.y, player_r)) {
                player.lives -= 1;

                for (int b = player_bullet_pool.count - 1; b >= 0; b--) {
                    enemy_bullet_pool.RemoveBullets(b);
                }

                if (player.lives >= 0) {
                    vfx_pool.SpawnVFX(VFXType::PlayerDead, player.x, player.y);

                    // Clear enemy bullets when player dies
                    enemy_bullet_pool.count = 0;

                    player.death_timer = 1.0f;
                    player.invincible = true;
                }
                break;
            }
        }
    }

    // Player vs Items (Collection)
    for (int i = item_pool.count - 1; i >= 0; i--) {
        auto& item = item_pool.items[i];

        const auto& item_in_array = GetItemTemplate(static_cast<int>(item.type));
        float item_r = item_in_array.hitbox_r;

        const auto& player_in_array = GetPlayerTemplate(static_cast<int>(player.type));
        float player_r = player_in_array.hitbox_r;

        if (CheckCircleCollision(player.x, player.y, player_r * 6.0f,
                                 item.x, item.y, item_r)) {
            if (item.type == ItemType::Power) {
                player.power = std::min(player.power + 1, 60);
            }
            else if (item.type == ItemType::Score) {
                player.score += 100;
            }
            item_pool.RemoveItem(i);
        }
    }
}