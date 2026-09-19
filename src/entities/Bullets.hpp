//
// Created by lucianle1024 on 25/8/26.
//

#ifndef NEOLSTG_BULLETS_HPP
#define NEOLSTG_BULLETS_HPP
#include <raylib.h>

enum class BulletOwner {
    Player,
    Enemy,
};

struct BulletPool {
    static constexpr int MAX = 1024;
    int count = 0;

    float x[MAX] = {};
    float y[MAX] = {};
    float vx[MAX] = {};
    float vy[MAX] = {};
    float radius[MAX] = {};
    int frame[MAX] = {};
    int type[MAX] = {};

    void SpawnBullets(float px, float py, float pvx, float pvy, float r, int f, int t = 0) {
        if (count >= MAX) return;
        x[count] = px;
        y[count] = py;
        vx[count] = pvx;
        vy[count] = pvy;
        radius[count] = r;
        frame[count] = f;
        type[count] = t;
        count++;
    }

    void RemoveBullets(int i) {
        count--;
        x[i] = x[count];
        y[i] = y[count];
        vx[i] = vx[count];
        vy[i] = vy[count];
        radius[i] = radius[count];
        frame[i] = frame[count];
        type[i] = type[count];
    }
};

struct BulletSpriteInfo {
    float src_x, src_y, frame_w, frame_h;
    int damage;
};

const BulletSpriteInfo& GetPlayerBulletSprite(int type);

const BulletSpriteInfo& GetEnemyBulletSprite(int type);

void UpdateBullets(BulletPool& pool, float delta_t, float canvas_w, float canvas_h);

void DrawBullets(const BulletPool& pool, Texture2D& sheet, BulletOwner owner, bool show_hitbox);

#endif //NEOLSTG_BULLETS_HPP