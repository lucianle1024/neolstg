//
// Created by lucianle1024 on 27/8/26.
//

#ifndef NEOLSTG_ITEM_HPP
#define NEOLSTG_ITEM_HPP
#include <raylib.h>

enum class ItemType {
    Placeholder,
    Power,
    Score
};

struct ItemTemplateInfo {
    int frame;
    float src_x, src_y, frame_w, frame_h, hitbox_r;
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
};

struct ItemPool {
    static constexpr int MAX = 1024;
    Item items[MAX];
    int count = 0;

    void RemoveItem(int i) {
        count--;
        items[i] = items[count];
    }

    void SpawnItem(ItemType type, float x, float y) {
        if (count >= MAX) return; // Prevent crash if array is full

        // Set default value
        items[count] = Item();

        items[count].type = type;
        items[count].x = x;
        items[count].y = y;

        count++;
    }
};

void UpdateItem(ItemPool& pool, float delta_t, float canvas_h);

void DrawItem(const ItemPool& pool, Texture2D& sheet, bool show_hitbox);

#endif //NEOLSTG_ITEM_HPP
