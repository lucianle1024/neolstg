//
// Created by lucianle1024 on 25/8/26.
//

#ifndef NEOLSTG_BULLETS_H
#define NEOLSTG_BULLETS_H

#include <raylib.h>
#include <span>
#include "../entity_data/bullets_data.h"

class Assets;
struct EnemyPool;

const BulletSpriteInfo& GetPlayerBulletSprite(int type);
const BulletSpriteInfo& GetEnemyBulletSprite(int type);
int SpawnBullets(
    BulletPool& pool,
    float x, float y,
    float vx, float vy,
    int frame, int type,
    std::span<const BulletStep> steps = {},
    float homingTurnRate = 0.0f,
    float homingDelay = 0.0f
);
void SetBulletDamage(BulletPool& pool, int i, int damage);
void SetBulletPiercing(BulletPool& pool, int i, bool piercing);
bool BulletHasHit(const BulletPool& pool, int i, int enemyId);
void MarkBulletHit(BulletPool& pool, int i, int enemyId);
void RemoveBullets(BulletPool& pool, int i);
void UpdateBullets(
    BulletPool& pool,
    float dt,
    float areaW, float areaH,
    float playerX, float playerY,
    Assets& assets,
    const EnemyPool* enemies = nullptr
);
void DrawBullets(const BulletPool& pool, Texture2D& sheet, BulletOwner owner);
void DrawBulletsHitbox(const BulletPool& pool);
inline void ClearBullets(BulletPool& pool) {pool.count = 0;}

#endif //NEOLSTG_BULLETS_H