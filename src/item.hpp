//
// Created by lucianle1024 on 27/8/26.
//

#ifndef NEOLSTG_ITEM_HPP
#define NEOLSTG_ITEM_HPP
#include <raylib.h>
#include <vector>

enum class ItemType {
    Placeholder,
    Power,
    Score
};

struct ItemTemplateInfo {
    int frame;
    float srcX, srcY, frameW, frameH, hitboxRadius;
};

const ItemTemplateInfo ItemTemplateTable[] = {
    // 0. Placeholder
    {0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},

    // 1. Power
    {1, 0.0f, 0.0f, 16.0f, 16.0f,  8.0f},

    // 2. Score
    {2, 0.0f, 0.0f, 16.0f, 16.0f,  8.0f},
};

struct Item {
    ItemType type = ItemType::Placeholder;
    float x = 0.0f;
    float y = 0.0f;
    float vx = 0.0f;
    float vy = -120.0f;
    float gravity = 120.0f;
};

inline void spawnItem(std::vector<Item>& items, ItemType type, float x, float y) {
    Item item;
    item.type = type;
    item.x = x;
    item.y = y;
    items.push_back(item);
}

inline void updateItem(std::vector<Item>& items, float dt, float canvasH) {
    for (int i = static_cast<int>(items.size()) - 1; i >= 0; i--) {
        auto& item = items[i];

        // Gravity
        item.vy += item.gravity * dt;

        item.x += item.vx * dt;
        item.y += item.vy * dt;

        // Despawn if falls off the bottom of the screen
        if (item.y > canvasH + 20.0f) {
            items.erase(items.begin() + i);
        }
    }
}

inline void drawItem(std::vector<Item>& items, Texture2D& sheet, bool showHitbox = false) {
    for (const auto& item : items) {
        const auto& info = ItemTemplateTable[static_cast<int>(item.type)];

        Rectangle src = { static_cast<float>(info.frame) * info.frameW,
                             info.srcY, info.frameW, info.frameH };

        Rectangle dst = { item.x - info.frameW / 2.0f, item.y - info.frameH / 2.0f,
                       info.frameW, info.frameH };

        DrawTexturePro(sheet, src, dst, {0, 0}, 0.0f, WHITE);

        if (showHitbox) {
            DrawCircleLines(static_cast<int>(item.x), static_cast<int>(item.y), info.hitboxRadius, GREEN);
        }
    }
}

#endif //NEOLSTG_ITEM_HPP
