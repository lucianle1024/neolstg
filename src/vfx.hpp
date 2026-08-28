//
// Created by lucianle1024 on 26/8/26.
//

#ifndef NEOLSTG_VFX_HPP
#define NEOLSTG_VFX_HPP
#include <raylib.h>
#include <vector>

// Templates
enum class VFXType {
    Placeholder,
    EnemyHit,
    EnemyDead,
    PlayerDead
};

struct VFXTemplateInfo {
    float srcX, srcY, frameW, frameH;
    int maxFrames;
    float animSpeed;
    int textureIndex;
};

// Database
const VFXTemplateInfo VFXTemplateTable[] = {
    // srcX, srcY, frameW, frameH, maxFrames, AnimSpeed

    // 0. Placeholder
    { 0.0f,  0.0f,  0.0f, 0.0f, 0, 0.0f, 0 },

    // 1. Enemy hit
    { 0.0f,  72.0f, 16.0f, 16.0f, 4, 0.05f, 0 },

    // 2. Enemy dead
    { 256.0f, 0.0f, 32.0f, 32.0f, 8, 0.1f, 0 },

    // 3. Player dead
    {128.0f,  0.0f,  32.0f, 47.0f, 6, 0.1f,  1 },
};

struct VFXInstance {
    VFXType type = VFXType::Placeholder;
    float x = 0.0f;
    float y = 0.0f;
    int spriteFrame = 0;
    float animTimer = 0.0f;
    bool finished = false; // True when animation ends
};

inline void spawnVFX(std::vector<VFXInstance>& vfxList, VFXType type, float x, float y) {
    VFXInstance v;
    v.type = type;
    v.x = x;
    v.y = y;

    vfxList.push_back(v);
}

inline void updateVFX(std::vector<VFXInstance>& vfxList, float dt) {
    for (int i = static_cast<int>(vfxList.size()) - 1; i >= 0; i--) {
        auto& v = vfxList[i];
        const auto& info = VFXTemplateTable[static_cast<int>(v.type)];

        // Animate
        v.animTimer += dt;
        if (v.animTimer >= info.animSpeed) {
            v.animTimer = 0.0f;
            v.spriteFrame++;

            // Mark for deletion when animation reaches last frame
            if (v.spriteFrame >= info.maxFrames) {
                v.finished = true;
            }
        }

        // Despawn when animation completes
        if (v.finished) {
            vfxList.erase(vfxList.begin() + i);
        }
    }
}

inline void drawVFX(std::vector<VFXInstance>& vfxList, Texture2D& objectsSheet, Texture2D& playerSheet) {
    for (const auto& v : vfxList) {
        const auto& info = VFXTemplateTable[static_cast<int>(v.type)];
        Texture2D& sheet = (info.textureIndex == 0) ? objectsSheet : playerSheet;

        Rectangle src = {
            info.srcX + static_cast<float>(v.spriteFrame) * info.frameW,
            info.srcY,
            info.frameW,
            info.frameH,
        };

        Rectangle dst = {
            v.x - info.frameW / 2.0f,
            v.y - info.frameH / 2.0f,
            info.frameW,
            info.frameH,
        };

        DrawTexturePro(sheet, src, dst, {0, 0}, 0.0f, WHITE);
    }
}

#endif //NEOLSTG_VFX_HPP
