//
// Created by lucianle1024 on 4/9/26.
//

#include "vfx.h"

static const VFXTemplateInfo vfxTable[] {
    // 0. Placeholder
    {},
  
    // 1. Enemy hit
    {
        .srcX = 0.0f, .srcY = 72.0f,
        .frameW = 16.0f, .frameH = 16.0f,
        .maxFrames = 4, .animSpeed = 0.05f,
        .textureIndex = 0, .vy = -120.0f
    },

    // 2. Enemy dead
    {
        .srcX = 256.0f, .srcY = 0.0f,
        .frameW = 32.0f, .frameH = 32.0f,
        .maxFrames = 8, .animSpeed = 0.1f,
        .textureIndex = 0, .vy = 0.0f
    },

    // 3. Player dead
    {
        .srcX = 128.0f, .srcY = 0.0f,
        .frameW = 32.0f, .frameH = 47.0f,
        .maxFrames = 6, .animSpeed = 0.1f,
        .textureIndex = 1, .vy = 0.0f
    }

};

const VFXTemplateInfo& GetVFXTemplate(int index) {
    return vfxTable[index];
}

void SpawnVFX(VFXPool& pool, VFXType type, float x, float y) {
    if (pool.count >= VFXPool::MAX) return;

    pool.vfx[pool.count] = VFXInstance();

    pool.vfx[pool.count].type = type;
    pool.vfx[pool.count].x = x;
    pool.vfx[pool.count].y = y;

    pool.count++;
}

void RemoveVFX(VFXPool& pool, int i) {
    pool.count--;
    pool.vfx[i] = pool.vfx[pool.count];
}

void UpdateVFX(VFXPool& pool, float dt) {
    for (int i = pool.count - 1; i >= 0; i--) {
        auto& v = pool.vfx[i];
        const auto& info = GetVFXTemplate(static_cast<int>(v.type));

        // Animate
        v.animTimer += dt;
        if (v.animTimer >= info.animSpeed) {
            v.animTimer = 0.0f;
            v.spriteFrame++;

            // Mark for deletion when animation reaches last frame
            if (v.spriteFrame >= info.maxFrames) {
                v.animDone = true;
            }
        }

        v.y += info.vy * dt;

        // Despawn when animation completes
        if (v.animDone) {
            RemoveVFX(pool, i);
        }
    }
}

void DrawVFX(VFXPool& pool, Texture2D& objectsSheet, Texture2D& playerSheet) {
    for (int i = 0; i < pool.count; i++) {
        const auto& v = pool.vfx[i];
        const auto& vfxProps = GetVFXTemplate(static_cast<int>(v.type));
        Texture2D& sheet = (vfxProps.textureIndex == 0) ? objectsSheet : playerSheet;

        Rectangle src = {
            .x = vfxProps.srcX + static_cast<float>(v.spriteFrame) * vfxProps.frameW,
            .y = vfxProps.srcY,
            .width = vfxProps.frameW,
            .height = vfxProps.frameH,
        };

        Rectangle dst = {
            .x = v.x - vfxProps.frameW / 2.0f,
            .y = v.y - vfxProps.frameH / 2.0f,
            .width = vfxProps.frameW,
            .height = vfxProps.frameH,
        };

        DrawTexturePro(sheet, src, dst, {0, 0}, 0.0f, WHITE);
    }
}