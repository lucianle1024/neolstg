//
// Created by lucianle1024 on 18/9/26.
//

#include "shot.h"

static const ShotTemplateInfo shotTable[] = {
    // 0. Placeholder
    {},

    // 1. Forward
    {
        .srcX = 144.0f,
        .srcY = 48.0f,
        .frameW = 16.0f,
        .frameH = 16.0f,
    }
};

const ShotTemplateInfo& GetShotTemplate(ShotType type) {
    return shotTable[static_cast<int>(type)];
}

void UpdateShot(Player& p, float delta_t) {
    float lerpSpeed = 30.0f;

    // Left option [0]
    float targetX0 = p.x - 30.0f;
    float targetY0 = p.y;
    p.option[0].x += (targetX0 - p.option[0].x) * lerpSpeed * delta_t;
    p.option[0].y += (targetY0 - p.option[0].y) * lerpSpeed * delta_t;

    // Left option [1]
    float targetX1 = p.x + 30.0f;
    float targetY1 = p.y;
    p.option[1].x += (targetX1 - p.option[1].x) * lerpSpeed * delta_t;
    p.option[1].y += (targetY1 - p.option[1].y) * lerpSpeed * delta_t;

    if (p.power < 20) {
        p.activeOption = 0;
    } else {
        p.activeOption = 2;
    }
}

void DrawShot(const Player& p, Texture2D& sheet) {
    const auto& shotInfo = GetShotTemplate(p.shotType);

    for (int i = 0; i < p.activeOption; i++) {
        const auto& option = p.option[i];

        Rectangle src = {
            .x = shotInfo.srcX,
            .y = shotInfo.srcY,
            .width = shotInfo.frameW,
            .height = shotInfo.frameH,
        };

        Rectangle dst = {
            .x = option.x,
            .y = option.y,
            .width = shotInfo.frameW,
            .height = shotInfo.frameH,
        };

        Vector2 origin = {
            .x = shotInfo.frameW / 2.0f,
            .y = shotInfo.frameH / 2.0f,
        };

        DrawTexturePro(sheet, src, dst, origin, 0.0f, WHITE);
    }
}

void ExecuteMainShoot(const Player& p, BulletPool& pool) {
    constexpr float speed = -900.0f;
    constexpr float radius = 4.0f;
    constexpr int frame = 0;
    constexpr int type = 0;

    switch (p.shotType) {
        case ShotType::Placeholder: {
            break;
        }
        case ShotType::Forward: {
            if (p.power < 20) {
                pool.SpawnBullets(p.x, p.y - 20.0f, 0.0f, speed, radius, frame, type);
            }
            else {
                pool.SpawnBullets(p.x - 10.0f, p.y - 20.0f, 0.0f, speed, radius, frame, type);
                pool.SpawnBullets(p.x + 10.0f, p.y - 20.0f, 0.0f, speed, radius, frame, type);
            }

            break;
        }
    }
}

void ExecuteOptionShoot(const Player& p, BulletPool& pool) {
    constexpr float speed = -600.0f;
    constexpr float radius = 4.0f;
    constexpr int frame = 0;
    constexpr int type = 1;

    switch (p.shotType) {
        case ShotType::Placeholder: {
            break;
        }
        case ShotType::Forward: {
            for (int i = 0; i < p.activeOption; i++) {
                float spreadVX = (i == 0) ? -100.0f : 100.0f;

                if (p.power >= 20 && p.power < 30) {
                    pool.SpawnBullets(p.option[i].x, p.option[i].y,0.0f, speed, radius, frame, type);
                }
                else if (p.power >= 30 && p.power < 40) {
                    pool.SpawnBullets(p.option[i].x, p.option[i].y, spreadVX - 50.0f, speed, radius, frame, type);
                    pool.SpawnBullets(p.option[i].x, p.option[i].y, spreadVX + 50.0f, speed, radius, frame, type);
                }
            }

            break;
        }
    }
}