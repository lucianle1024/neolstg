//
// Created by lucianle1024 on 27/8/26.
//

#ifndef NEOLSTG_ITEM_H
#define NEOLSTG_ITEM_H

#include <raylib.h>
#include "../entity_data/item_data.h"

const ItemTemplateInfo& GetItemTemplate(int index);
void SpawnItem(
    ItemPool& pool, ItemType type,
    float x, float y,
    float vx = 0.0f, float vy = -120.0f,
    float burstTime = 0.0f
);
void SpawnItemBurst(
    ItemPool& pool, ItemType type,
    int count,
    float x, float y,
    float speed, float burstTime = 0.5f
);
void RemoveItem(ItemPool& pool, int i);
void UpdateItem(ItemPool& pool, float dt, float areaH);
void DrawItem(const ItemPool& pool, Texture2D& sheet);
void DrawItemHitbox(const ItemPool& pool);
inline void ClearItem(ItemPool& pool) {pool.count = 0;}

#endif //NEOLSTG_ITEM_H
