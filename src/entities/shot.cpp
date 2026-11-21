//
// Created by lucianle1024 on 18/9/26.
//

#include "shot.h"
#include <cmath>
#include "../systems/config.h"

static const ShotTemplateInfo shotTable[] = {
    // 0. Placeholder
    {},

    // 1. Homing (temp sprite)
{
        .srcX = 144.0f,
        .srcY = 48.0f,
        .frameW = 16.0f,
        .frameH = 16.0f,
    },

    // 2. Forward (to be implemented)

    // 3. Spread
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

void UpdateShot(Player& p, float dt) {
    float lerpSpeed = 30.0f;

    // Left option [0]
    float targetX0 = p.x - 30.0f;
    float targetY0 = p.y;
    p.option[0].x = std::lerp(p.option[0].x, targetX0, lerpSpeed * dt);
    p.option[0].y = std::lerp(p.option[0].y, targetY0, lerpSpeed * dt);

    // Left option [1]
    float targetX1 = p.x + 30.0f;
    float targetY1 = p.y;
    p.option[1].x = std::lerp(p.option[1].x, targetX1, lerpSpeed * dt);
    p.option[1].y = std::lerp(p.option[1].y, targetY1, lerpSpeed * dt);

    if (p.power < 10) {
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
    constexpr int frame = 0;
    constexpr int type = 0;

    switch (p.shotType) {
        case ShotType::Placeholder: {
            break;
        }
        case ShotType::Homing: {
            // constexpr float speed = -520.0f;
            // constexpr float turnRate = 6.0f;   // radians/sec
            // constexpr float delay = 0.10f;     // fly straight briefly, then curve
            //
            // SpawnBullets(pool, p.x, p.y - 20.0f, 0.0f, speed,
            //              frame, type, {}, turnRate, delay);
            //
            // if (p.power >= 10) {
            //     SpawnBullets(pool, p.x - 10.0f, p.y - 20.0f, -60.0f, speed,
            //                  frame, type, {}, turnRate, delay);
            //     SpawnBullets(pool, p.x + 10.0f, p.y - 20.0f,  60.0f, speed,
            //                  frame, type, {}, turnRate, delay);
            // }
            //
            // break;
        }
        case ShotType::Spread: {
            constexpr float speed = -900.0f;

            if (p.power < 20) {
                SpawnBullets(pool, p.x, p.y - 20.0f, 0.0f, speed, frame, type);
            }
            else if (p.power >= 20 && p.power < 40) {
                SpawnBullets(pool, p.x - 10.0f, p.y - 20.0f, 0.0f, speed, frame, type);
                SpawnBullets(pool, p.x + 10.0f, p.y - 20.0f, 0.0f, speed, frame, type);
            }
            else if (p.power >= 40 && p.power <= Config::MAX_POWER) {
                SpawnBullets(pool, p.x, p.y - 20.0f, 0.0f, speed, frame, type);
                SpawnBullets(pool, p.x - 10.0f, p.y - 20.0f, -30.0f, speed, frame, type);
                SpawnBullets(pool, p.x + 10.0f, p.y - 20.0f, 30.0f, speed, frame, type);
            }

            break;
        }
    }
}

void ExecuteOptionShoot(const Player& p, BulletPool& pool) {
    constexpr int frame = 0;
    constexpr int type = 1;

    switch (p.shotType) {
        case ShotType::Placeholder: {
            break;
        }
        case ShotType::Homing: {
            constexpr float speed = -420.0f;
            constexpr float turnRate = 8.0f;
            constexpr float delay = 0.15f;

            for (int i = 0; i < p.activeOption; i++) {
                SpawnBullets(pool, p.option[i].x, p.option[i].y, 0.0f, speed,
                             frame, type, {}, turnRate, delay);
            }

            break;
        }
        case ShotType::Spread: {
            constexpr float speed = -600.0f;

            for (int i = 0; i < p.activeOption; i++) {
                float spreadVX = (i == 0) ? -50.0f : 50.0f;
                float innerVX = spreadVX + ((i == 0) ? 50.0f : -50.0f);
                float outerVX = spreadVX + ((i == 0) ? -20.0f : 20.0f);

                if (p.power >= 10 && p.power < 30) {
                    SpawnBullets(pool, p.option[i].x, p.option[i].y,0.0f, speed, frame, type);
                }
                else if (p.power >= 30 && p.power < Config::MAX_POWER) {
                    SpawnBullets(pool, p.option[i].x, p.option[i].y, innerVX, speed, frame, type);
                    SpawnBullets(pool, p.option[i].x, p.option[i].y, outerVX, speed + 100.0f, frame, type);
                }
                else if (p.power == Config::MAX_POWER) {
                    SpawnBullets(pool, p.option[i].x, p.option[i].y, spreadVX - 40.0f, speed + 40.0f, frame, type);
                    SpawnBullets(pool, p.option[i].x, p.option[i].y, spreadVX, speed, frame, type);
                    SpawnBullets(pool, p.option[i].x, p.option[i].y, spreadVX + 40.0f, speed + 40.0f, frame, type);
                }
            }

            break;
        }
    }
}