//
// Created by lucianle1024 on 26/8/26.
//

#ifndef NEOLSTG_VFX_HPP
#define NEOLSTG_VFX_HPP
#include <raylib.h>

// Templates
enum class VFXType {
    Placeholder,
    EnemyHit,
    EnemyDead,
    PlayerDead
};

struct VFXTemplateInfo {
    float src_x, src_y, frame_w, frame_h;
    int max_frames;
    float anim_speed;
    int texture_index;
    float vy;
};

// Database
const VFXTemplateInfo VFXTemplateTable[] = {
    // srcX, srcY, frameW, frameH, maxFrames, AnimSpeed

    // 0. Placeholder
    { 0.0f,  0.0f,  0.0f, 0.0f, 0, 0.0f, 0, 0.0f },

    // 1. Enemy hit
    { 0.0f,  72.0f, 16.0f, 16.0f, 4, 0.05f, 0, -120.0f },

    // 2. Enemy dead
    { 256.0f, 0.0f, 32.0f, 32.0f, 8, 0.1f, 0, 0.0f },

    // 3. Player dead
    {128.0f,  0.0f,  32.0f, 47.0f, 6, 0.1f,  1, 0.0f },
};

struct VFXInstance {
    VFXType type = VFXType::Placeholder;
    float x = 0.0f;
    float y = 0.0f;
    int sprite_frame = 0;
    float anim_timer = 0.0f;
    bool anim_done = false; // True when animation ends
};

struct VFXPool {
    static constexpr int MAX = 1024;
    VFXInstance vfx[MAX];
    int count = 0;

    void RemoveVFX(int i) {
        count--;
        vfx[i] = vfx[count];
    }

    void SpawnVFX(VFXType type, float x, float y) {
        if (count >= MAX) return;

        vfx[count] = VFXInstance();

        vfx[count].type = type;
        vfx[count].x = x;
        vfx[count].y = y;

        count++;
    }
};

void UpdateVFX(VFXPool& pool, float delta_t);

void DrawVFX(VFXPool& pool, Texture2D& objects_sheet, Texture2D& player_sheet);

#endif //NEOLSTG_VFX_HPP
