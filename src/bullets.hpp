//
// Created by lucianle1024 on 25/8/26.
//

#ifndef NEOLSTG_BULLETS_HPP
#define NEOLSTG_BULLETS_HPP
#include <raylib.h>

struct BulletPool {
    static constexpr int MAX = 1000;
    int count = 0;

    float x[MAX] = {};
    float y[MAX] = {};
    float vx[MAX] = {};
    float vy[MAX] = {};
    float radius[MAX] = {};
    int frame[MAX] = {};
    int type[MAX] = {};

    void spawn(float px, float py, float pvx, float pvy, float r, int f, int t = 0) {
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

    void remove(int i) {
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
    float srcX, srcY, frameWidth, frameHeight;
};

const BulletSpriteInfo PlayerBulletSpriteTable[] = {
    {0, 23, 16 ,16},
};

const BulletSpriteInfo EnemyBulletSpriteTable[] = {
    {0, 23, 16 ,16},
};

inline void updateBullets(BulletPool& pool, float dt, float canvasWidth, float canvasHeight) {
    for (int i = pool.count - 1; i >= 0; i--) {
        pool.x[i] += pool.vx[i] * dt;
        pool.y[i] += pool.vy[i] * dt;

        if (pool.x[i] < -50.0f || pool.x[i] > canvasWidth + 50.0f ||
            pool.y[i] < -50.0f || pool.y[i] > canvasHeight + 50.0f) {
            pool.remove(i);
        }
    }
}

inline void drawBullets(const BulletPool& pool, Texture2D& sheet, const BulletSpriteInfo* spriteTable, bool showHitbox = false) {
    for (int i = 0; i < pool.count; i++) {
        const auto& info = spriteTable[pool.type[i]];
        Rectangle src = {info.srcX + static_cast<float>(pool.frame[i]) * info.frameWidth,
                            info.srcY, info.frameWidth, info.frameHeight};
        Rectangle dst = {pool.x[i] - info.frameWidth / 2.0f,
                         pool.y[i] - info.frameHeight / 2.0f,
                            info.frameWidth, info.frameHeight};
        DrawTexturePro(sheet, src, dst, {0, 0}, 0.0f, WHITE);

        if (showHitbox) {
            DrawCircleLines(static_cast<int>(pool.x[i]), static_cast<int>(pool.y[i]), pool.radius[i], WHITE);
        }
    }
}
#endif //NEOLSTG_BULLETS_HPP
