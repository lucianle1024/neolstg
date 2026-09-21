//
// Created by lucianle1024 on 25/8/26.
//

#ifndef NEOLSTG_BULLETS_H
#define NEOLSTG_BULLETS_H

#include <raylib.h>
#include "../entity_data/bullets_data.h"

const BulletSpriteInfo& GetPlayerBulletSprite(int type);
const BulletSpriteInfo& GetEnemyBulletSprite(int type);
void SpawnBullets(BulletPool& pool,
                  float x, float y, float vx, float vy,
                  float r, int f, int t);
void RemoveBullets(BulletPool& pool, int i);
void UpdateBullets(BulletPool& pool, float dt, float canvasW, float canvasH);
void DrawBullets(const BulletPool& pool, Texture2D& sheet, BulletOwner owner, bool showHitbox);

#endif //NEOLSTG_BULLETS_H