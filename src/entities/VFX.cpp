//
// Created by lucianle1024 on 4/9/26.
//

#include "VFX.hpp"

void UpdateVFX(VFXPool& pool, float delta_t) {
    for (int i = pool.count - 1; i >= 0; i--) {
        auto& v = pool.vfx[i];
        const auto& info = VFXTemplateTable[static_cast<int>(v.type)];

        // Animate
        v.anim_timer += delta_t;
        if (v.anim_timer >= info.anim_speed) {
            v.anim_timer = 0.0f;
            v.sprite_frame++;

            // Mark for deletion when animation reaches last frame
            if (v.sprite_frame >= info.max_frames) {
                v.anim_done = true;
            }
        }

        v.y += info.vy * delta_t;

        // Despawn when animation completes
        if (v.anim_done) {
            pool.RemoveVFX(i);
        }
    }
}

void DrawVFX(VFXPool& pool, Texture2D& objects_sheet, Texture2D& player_sheet) {
    for (int i = 0; i < pool.count; i++) {
        const auto& v = pool.vfx[i];
        const auto& info = VFXTemplateTable[static_cast<int>(v.type)];
        Texture2D& sheet = (info.texture_index == 0) ? objects_sheet : player_sheet;

        Rectangle src = {
            info.src_x + static_cast<float>(v.sprite_frame) * info.frame_w,
            info.src_y,
            info.frame_w,
            info.frame_h,
        };

        Rectangle dst = {
            v.x - info.frame_w / 2.0f,
            v.y - info.frame_h / 2.0f,
            info.frame_w,
            info.frame_h,
        };

        DrawTexturePro(sheet, src, dst, {0, 0}, 0.0f, WHITE);
    }
}