//
// Created by lucianle1024 on 4/9/26.
//

#include "item.h"

static const ItemTemplateInfo itemTable[] {
    // 0. Placeholder
    {},

    // 1. Power
    {
        .frame = 0,
        .srcX = 0.0f,
        .srcY = 0.0f,
        .frameW = 16.0f,
        .frameH = 16.0f,
        .hitboxR = 8.0f
    },

    // 2. Score
    {
        .frame = 1,
        .srcX = 0.0f,
        .srcY = 0.0f,
        .frameW = 16.0f,
        .frameH = 16.0f,
        .hitboxR = 8.0f
    },

};

const ItemTemplateInfo& GetItemTemplate(int index) {
    return itemTable[index];
}

void SpawnItem(
    ItemPool& pool, ItemType type, float x, float y, float vx, float vy) {
    if (pool.count >= ItemPool::MAX) return; // Prevent crash if array is full

    // Set default value
    pool.items[pool.count] = Item();

    pool.items[pool.count].type = type;
    pool.items[pool.count].x = x;
    pool.items[pool.count].y = y;
    pool.items[pool.count].vx = vx;
    pool.items[pool.count].vy = vy;

    pool.count++;
}

void RemoveItem(ItemPool& pool, int i) {
    pool.count--;
    pool.items[i] = pool.items[pool.count];
}

void UpdateItem(ItemPool& pool, float dt, float areaH) {
    constexpr float gravity = 120.0f;

    for (int i = pool.count - 1; i >= 0; i--) {
        auto& item = pool.items[i];

        item.vy += gravity * dt;
        item.x += item.vx * dt;
        item.y += item.vy * dt;

        if (item.y > areaH + 20.0f) {
            RemoveItem(pool, i);
        }
    }
}

void DrawItem(const ItemPool& pool, Texture2D& sheet) {
    // Loop forwards based on the active count
    for (int i = 0; i < pool.count; i++) {
        const auto& item = pool.items[i];
        const auto& itemProps = GetItemTemplate(static_cast<int>(item.type));

        Rectangle src = {
            .x = static_cast<float>(itemProps.frame) * itemProps.frameW,
            .y = itemProps.srcY,
            .width = itemProps.frameW,
            .height = itemProps.frameH
        };

        Rectangle dst = {
            .x = item.x - itemProps.frameW / 2.0f,
            .y = item.y - itemProps.frameH / 2.0f,
            .width = itemProps.frameW,
            .height = itemProps.frameH
        };

        DrawTexturePro(sheet, src, dst, {0, 0}, 0.0f, WHITE);
    }
}

void DrawItemHitbox(const ItemPool& pool) {
    for (int i = 0; i < pool.count; i++) {
        const auto& item = pool.items[i];
        const auto& itemProps = GetItemTemplate(static_cast<int>(item.type));

        DrawCircleLines(
            static_cast<int>(item.x),
            static_cast<int>(item.y),
            itemProps.hitboxR,
            BLUE
        );
    }
}