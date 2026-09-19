//
// Created by lucianle1024 on 3/9/26.
//

#include "Bullets.hpp"

static const BulletSpriteInfo player_bullet_array[] = {
    // 0. Player shot
    {67, 25, 12 ,13, 1},

    // 1. Forward shot
    {64, 48, 16, 16, 2}
};

static const BulletSpriteInfo enemy_bullet_array[] = {
    {0, 23, 16 ,16, 1},
};

const BulletSpriteInfo& GetPlayerBulletSprite(int type) {
    return player_bullet_array[type];
}

const BulletSpriteInfo& GetEnemyBulletSprite(int type) {
    return enemy_bullet_array[type];
}

void UpdateBullets(BulletPool& pool, float delta_t, float canvas_w, float canvas_h) {
    for (int i = pool.count - 1; i >= 0; i--) {
        pool.x[i] += pool.vx[i] * delta_t;
        pool.y[i] += pool.vy[i] * delta_t;

        if (pool.x[i] < -50.0f || pool.x[i] > canvas_w + 50.0f ||
            pool.y[i] < -50.0f || pool.y[i] > canvas_h + 50.0f) {
            pool.RemoveBullets(i);
        }
    }
}

void DrawBullets(const BulletPool& pool, Texture2D& sheet, BulletOwner owner, bool show_hitbox = false) {
    for (int i = 0; i < pool.count; i++) {
        const auto& info = (owner == BulletOwner::Player)
            ? GetPlayerBulletSprite(pool.type[i])
            : GetEnemyBulletSprite(pool.type[i]);

        Rectangle src = {info.src_x + static_cast<float>(pool.frame[i]) * info.frame_w,
                            info.src_y, info.frame_w, info.frame_h};

        Rectangle dst = {pool.x[i] - info.frame_w / 2.0f,
                         pool.y[i] - info.frame_h / 2.0f,
                         info.frame_w, info.frame_h};

        DrawTexturePro(sheet, src, dst, {0, 0}, 0.0f, WHITE);

        if (show_hitbox) {
            DrawCircleLines(static_cast<int>(pool.x[i]), static_cast<int>(pool.y[i]), pool.radius[i], WHITE);
        }
    }
}