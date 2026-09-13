//
// Created by lucianle1024 on 4/9/26.
//

#include "Item.hpp"

static const ItemTemplateInfo item_array[] {
    // 0. Placeholder
    {},

    // 1. Power
    {1, 0.0f, 0.0f, 16.0f, 16.0f,  8.0f},

    // 2. Score
    {2, 0.0f, 0.0f, 16.0f, 16.0f,  8.0f},
};

const ItemTemplateInfo& GetItemTemplate(int index) {
    return item_array[index];
}

void UpdateItem(ItemPool& pool, float delta_t, float canvas_h) {
    constexpr float gravity = 120.0f;

    for (int i = pool.count - 1; i >= 0; i--) {
        auto& item = pool.items[i];

        item.vy += gravity * delta_t;
        item.x += item.vx * delta_t;
        item.y += item.vy * delta_t;

        if (item.y > canvas_h + 20.0f) {
            pool.RemoveItem(i);
        }
    }
}

void DrawItem(const ItemPool& pool, Texture2D& sheet, bool show_hitbox = false) {
    // Loop forwards based on the active count
    for (int i = 0; i < pool.count; i++) {
        const auto& item = pool.items[i];
        const auto& info = GetItemTemplate(static_cast<int>(item.type));

        Rectangle src = { static_cast<float>(info.frame) * info.frame_w,
                          info.src_y, info.frame_w, info.frame_h };

        Rectangle dst = { item.x - info.frame_w / 2.0f, item.y - info.frame_h / 2.0f,
                          info.frame_w, info.frame_h };

        DrawTexturePro(sheet, src, dst, {0, 0}, 0.0f, WHITE);

        if (show_hitbox) {
            DrawCircleLines(static_cast<int>(item.x), static_cast<int>(item.y), info.hitbox_r, GREEN);
        }
    }
}