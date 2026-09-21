//
// Created by lucianle1024 on 20/9/26.
//

#ifndef NEOLSTG_VFX_DATA_H
#define NEOLSTG_VFX_DATA_H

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
    float vy;
};

struct VFXInstance {
    VFXType type = VFXType::Placeholder;
    float x = 0.0f;
    float y = 0.0f;
    int spriteFrame = 0;
    float animTimer = 0.0f;
    bool animDone = false; // True when animation ends
};

struct VFXPool {
    static constexpr int MAX = 1024;
    VFXInstance vfx[MAX];
    int count = 0;
};

#endif //NEOLSTG_VFX_DATA_H
