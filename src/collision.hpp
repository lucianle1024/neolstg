//
// Created by lucianle1024 on 26/8/26.
//

#ifndef NEOLSTG_COLLISION_HPP
#define NEOLSTG_COLLISION_HPP
#include "player.hpp"
#include "enemy.hpp"
#include "bullets.hpp"
#include "item.hpp"
#include "vfx.hpp"

inline bool checkCircleCollision(float x1, float y1, float r1, float x2, float y2, float r2) {
    float dx = x2 - x1;
    float dy = y2 - y1;
    float distSq = dx * dx + dy * dy;
    float radSum = r1 + r2;

    return distSq < radSum * radSum;
}

inline void checkCollision(Player& player, std::vector<Enemy>& enemies,
                           BulletPool& playerBullets, BulletPool& enemyBullets,
                           std::vector<VFXInstance>& vfxList, std::vector<Item>& items) {
    // Player Bullets vs Enemies
    for (int b = playerBullets.count - 1; b >= 0; b--) {
        bool bulletHit = false;

        for (auto& e : enemies) {
            if (!e.alive) continue;

            // Look up the hitbox radius for this enemy type
            float enemyRadius = EnemyTemplateTable[static_cast<int>(e.type)].hitboxRadius;

            if (checkCircleCollision(playerBullets.x[b], playerBullets.y[b], playerBullets.radius[b],
                                     e.x, e.y, enemyRadius)) {
                // Enemy takes damage
                e.currentHealth -= 1;
                e.flashTimer = 0.05f;
                spawnVFX(vfxList, VFXType::EnemyHit, playerBullets.x[b], playerBullets.y[b]);

                if (e.currentHealth <= 0) {
                    e.alive = false;
                    spawnVFX(vfxList, VFXType::EnemyDead, e.x, e.y);
                    spawnItem(items, ItemType::Power, e.x, e.y);
                    spawnItem(items, ItemType::Score, e.x, e.y + 15.0f);
                }

                bulletHit = true;
                break; // Bullet is destroyed, stop checking it against other enemies
            }
        }

        if (bulletHit) {
            playerBullets.remove(b); // Swap-and-pop the bullet
        }
    }

    // Enemy Bullets vs Player
    if (!player.invincible) {
        for (int b = enemyBullets.count - 1; b >= 0; b--) {
            if (checkCircleCollision(enemyBullets.x[b], enemyBullets.y[b], enemyBullets.radius[b],
                                     player.x, player.y, player.hitboxRadius)) {
                player.lives -= 1;
                enemyBullets.remove(b);

                if (player.lives >= 0) {
                    spawnVFX(vfxList, VFXType::PlayerDead, player.x, player.y);

                    // Clear enemy bullets when player dies
                    enemyBullets.count = 0;

                    player.deathTimer = 0.5f;
                    player.invincible = true;
                }
                break; // Stop checking when player is invincible
            }
        }
    }

    // Player vs Enemy
    if (!player.invincible) {
        for (auto& e : enemies) {
            if (!e.alive) continue;

            float enemyRadius = EnemyTemplateTable[static_cast<int>(e.type)].hitboxRadius;

            if (checkCircleCollision(e.x, e.y, enemyRadius,
                                     player.x, player.y, player.hitboxRadius)) {
                player.lives -= 1;

                for (int b = playerBullets.count - 1; b >= 0; b--) {
                    enemyBullets.remove(b);
                }

                if (player.lives >= 0) {
                    spawnVFX(vfxList, VFXType::PlayerDead, player.x, player.y);

                    // Clear enemy bullets when player dies
                    enemyBullets.count = 0;

                    player.deathTimer = 1.0f;
                    player.invincible = true;
                }
                break;
            }
        }
    }

    // Player vs Items (Collection)
    for (int i = static_cast<int>(items.size()) - 1; i >= 0; i--) {
        const auto& info = ItemTemplateTable[static_cast<int>(items[i].type)];

        if (checkCircleCollision(player.x, player.y, player.hitboxRadius * 6.0f,
                                 items[i].x, items[i].y, info.hitboxRadius)) {
            if (items[i].type == ItemType::Power) {
                player.power = std::min(player.power + 1, 60);
            }
            else if (items[i].type == ItemType::Score) {
                player.score += 100;
            }
            items.erase(items.begin() + i);
        }
    }
}

#endif //NEOLSTG_COLLISION_HPP
