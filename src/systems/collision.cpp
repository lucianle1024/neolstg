//
// Created by lucianle1024 on 4/9/26.
//

#include <raylib.h>
#include "collision.h"
#include "config.h"
#include "../entities/vfx.h"
#include "../entities/bullets.h"
#include "../entities/item.h"

namespace Collision {
    void KillPlayer(
        Player& player,
        VFXPool& vfxPool,
        ItemPool& itemPool,
        BulletPool& enemyBulletPool,
        Assets& assets,
        float deathTime
    ) {
        player.lives -= 1;
        assets.PlaySFX("player_dead");

        if (player.lives < 0) return;  // game over: no drops

        SpawnVFX(vfxPool, VFXType::PlayerDead, player.x, player.y);
        ClearBullets(enemyBulletPool);

        // Lose power now, drop exactly what was lost
        int lost = std::min(player.power, 10);
        player.power -= lost;
        player.bombs = player.startBombs;
        SpawnItemBurst(itemPool, ItemType::Power, 5, player.x, player.y, 150.0f);

        player.deathTimer = deathTime;
        player.invincible = true;
    }

    void CheckCollision(
        Player& player,
        EnemyPool& enemyPool,
        BulletPool& playerBulletPool,
        BulletPool& enemyBulletPool,
        VFXPool& vfxPool,
        ItemPool& itemPool,
        Script& script,
        Assets& assets,
        Debug& debug
    ) {
        // Player Bullets vs Enemies
        for (int b = playerBulletPool.count - 1; b >= 0; b--) {
            bool removeBullet = false;
            const bool piercing = playerBulletPool.pierce[b] != 0;

            for (int i = 0; i < enemyPool.count; i++) {
                auto& e = enemyPool.enemies[i];

                if (!e.alive) continue;

                // Look up the hitbox radius for this enemy type
                const auto& enemyInTable = GetEnemyTemplate(static_cast<int>(e.type));
                float enemyR = enemyInTable.hitboxR;

                if (!CheckCollisionCircles(
                    Vector2{playerBulletPool.x[b], playerBulletPool.y[b]},
                    playerBulletPool.radius[b],
                    Vector2{e.x, e.y},
                    enemyR
                )) continue;

                // Never damage the same enemy twice
                if (piercing && BulletHasHit(playerBulletPool, b, e.id)) continue;

                // Enemy takes damage
                EnemyDamageResult result = DamageEnemy(e, playerBulletPool.damage[b]);
                if (result != EnemyDamageResult::Ignored) {
                    e.flashTimer = 0.05f;
                    SpawnVFX(vfxPool, VFXType::EnemyHit, playerBulletPool.x[b], playerBulletPool.y[b]);
                    assets.PlaySFX("enemy_hit");
                    player.score += 10;
                }

                if (result == EnemyDamageResult::PhaseCleared) {
                    script.OnBossPhaseCleared(e.id, e.boss.phaseIndex + 1);
                }
                else if (result == EnemyDamageResult::Died) {
                    SpawnVFX(vfxPool, VFXType::EnemyDead, e.x, e.y);
                    script.OnEnemyDeath(e.id, e.x, e.y);
                    assets.PlaySFX("enemy_dead");
                }

                if (piercing) {
                    if (result != EnemyDamageResult::Ignored) {
                        MarkBulletHit(playerBulletPool, b, e.id);
                    }

                    if (playerBulletPool.hitCount[b] >= BulletPool::MAX_PIERCE_HITS) {
                        removeBullet = true;
                        break;
                    }
                }
                else {
                    removeBullet = true;
                    break; // Bullet is destroyed, stop checking it against other enemies
                }
            }

            if (removeBullet) {
                RemoveBullets(playerBulletPool, b); // Swap-and-pop the bullet
            }
        }

        // Enemy Bullets vs Player
        if (!player.invincible) {
            for (int b = enemyBulletPool.count - 1; b >= 0; b--) {
                const auto& playerInTable= GetPlayerTemplate(static_cast<int>(player.type));
                float playerR = playerInTable.hitboxR;

                if (CheckCollisionCircles(
                    Vector2{enemyBulletPool.x[b], enemyBulletPool.y[b]},
                    enemyBulletPool.radius[b],
                    Vector2{player.x, player.y},
                    playerR
                )) {
                    debug.hit = true;
                    if (!player.invincible && !debug.invincible) {
                        RemoveBullets(enemyBulletPool, b);
                        KillPlayer(player, vfxPool, itemPool, enemyBulletPool, assets, 0.5f);
                        break; // Stop checking when player is invincible
                    }
                }
            }
        }

        // Player vs Enemy
        if (!player.invincible) {
            for (int i = 0; i < enemyPool.count; i++) {
                auto& e = enemyPool.enemies[i];

                if (!e.alive) continue;

                const auto& enemyInTable = GetEnemyTemplate(static_cast<int>(e.type));
                float enemyR = enemyInTable.hitboxR;

                const auto& playerInTable = GetPlayerTemplate(static_cast<int>(player.type));
                float playerR = playerInTable.hitboxR;

                if (CheckCollisionCircles(
                    Vector2{e.x, e.y},
                    enemyR,
                    Vector2{player.x, player.y},
                    playerR
                )) {
                    debug.hit = true;
                    if (!player.invincible && !debug.invincible) {
                        KillPlayer(player, vfxPool, itemPool, enemyBulletPool, assets, 1.0f);
                        break;
                    }
                }
            }
        }

        // Player vs Items (Collection)
        if (player.deathTimer <= 0.0f) {
            for (int i = itemPool.count - 1; i >= 0; i--) {
                auto& item = itemPool.items[i];

                const auto& itemInTable = GetItemTemplate(static_cast<int>(item.type));
                float itemR = itemInTable.hitboxR;

                const auto& playerInTable = GetPlayerTemplate(static_cast<int>(player.type));
                float playerR = playerInTable.collectR;

                if (CheckCollisionCircles(
                    Vector2{player.x, player.y},
                    playerR,
                    Vector2{item.x, item.y},
                    itemR
                )) {
                    if (item.type == ItemType::Power) {
                        player.power = std::min(player.power + 1, Config::MAX_POWER);
                    }
                    else if (item.type == ItemType::Score) {
                        player.score += 10000;
                    }
                    assets.PlaySFX("item_collect");
                    RemoveItem(itemPool, i);
                }
            }
        }
    }
}