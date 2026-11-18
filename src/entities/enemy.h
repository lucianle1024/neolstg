//
// Created by lucianle1024 on 25/8/26.
//

#ifndef NEOLSTG_ENEMY_H
#define NEOLSTG_ENEMY_H

#include <raylib.h>
#include <span>
#include "../entity_data/enemy_data.h"

const EnemyTemplateInfo& GetEnemyTemplate(int index);
int SpawnEnemy(
    EnemyPool& pool,
    EnemyType type,
    int hpOverride,
    float x, float y,
    float vx, float vy
);
void RemoveEnemy(EnemyPool& pool, int i);
void UpdateEnemy(EnemyPool& pool, float dt, float areaW, float areaH);
void DrawEnemy(EnemyPool& pool, Texture2D& sheet, Texture2D& flash);
void DrawEnemyHitbox(const EnemyPool& pool);
void ResetEnemyID();
inline void ClearEnemy(EnemyPool& pool) {pool.count = 0;}
bool ConfigureBoss(Enemy& enemy, std::span<const int> phaseHP);
EnemyDamageResult DamageEnemy(Enemy& enemy, int damage);

#endif //NEOLSTG_ENEMY_H
