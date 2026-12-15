//
// Created by lucianle1024 on 18/9/26.
//

#include "shot.h"
#include <cmath>
#include "../systems/config.h"

static ShotTemplateInfo shotTable[3] = {};

ShotTemplateInfo& GetShotTemplate(ShotType type) {
    return shotTable[static_cast<int>(type)];
}

ShotTemplateInfo& EditShotTemplate(int index) {
    return shotTable[index];
}

std::string GetShotTypeName(ShotType type){
    switch (type) {
        case ShotType::Homing: return "Homing";
        case ShotType::Forward: return "Forward";
        case ShotType::Spread: return "Spread";
        case ShotType::Placeholder: return "Placeholder";
    }
    return "Unknown";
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

static int SpawnProfileBullets(
    BulletPool& pool,
    float x, float y, float vx, float vy,
    int frame, int type, int damage,
    std::span<const BulletStep> steps = {},
    float homingTurnRate = 0.0f,
    float homingDelay = 0.0f,
    bool piercing = false
) {
    const int i = SpawnBullets(
        pool,
        x, y, vx, vy,
        frame, type, steps,
        homingTurnRate, homingDelay
    );
    SetBulletDamage(pool, i, damage);
    if (piercing) SetBulletPiercing(pool, i, true);
    return i;
}

void ExecuteMainShoot(const Player& p, BulletPool& pool) {
    constexpr int frame = 0;
    constexpr int type = 0;

    int damage = GetShotTemplate(p.shotType).mainDamage;

    constexpr float speed = -900.0f;

    if (p.power < 20) {
        SpawnProfileBullets(
            pool,
            p.x, p.y - 20.0f, 0.0f,
            speed, frame, type, damage
        );
    }
    else if (p.power >= 20 && p.power < 30) {
        SpawnProfileBullets(
            pool,
            p.x - 10.0f, p.y - 20.0f, 0.0f,
            speed, frame, type, damage
        );
        SpawnProfileBullets(
            pool,
            p.x + 10.0f, p.y - 20.0f, 0.0f,
            speed, frame, type, damage
        );
    }
    else if (p.power >= 30 && p.power < 40) {
        SpawnProfileBullets(
            pool,
            p.x, p.y - 20.0f, 0.0f,
            speed, frame, type, damage
        );
        SpawnProfileBullets(
            pool,
            p.x - 10.0f, p.y - 20.0f, -30.0f,
            speed, frame, type, damage
        );
        SpawnProfileBullets(
            pool,
            p.x + 10.0f, p.y - 20.0f, 30.0f,
            speed, frame, type, damage
        );
    }
    else if (p.power >= 40 && p.power < Config::MAX_POWER) {
        SpawnProfileBullets(
            pool,
            p.x - 10.0f, p.y - 20.0f, -10.0f,
            speed, frame, type, damage
        );
        SpawnProfileBullets(
            pool,
            p.x + 10.0f, p.y - 20.0f, 10.0f,
            speed, frame, type, damage
        );
        SpawnProfileBullets(
            pool,
            p.x - 10.0f, p.y - 20.0f, -90.0f,
            speed, frame, type, damage
        );
        SpawnProfileBullets(
            pool,
            p.x + 10.0f, p.y - 20.0f, 90.0f,
            speed, frame, type, damage
        );
    }
    else if (p.power == Config::MAX_POWER) {
        SpawnProfileBullets(
            pool,
            p.x, p.y - 20.0f, 0.0f,
            speed, frame, type, damage
        );
        SpawnProfileBullets(
            pool,
            p.x - 10.0f, p.y - 20.0f, -30.0f,
            speed, frame, type, damage
        );
        SpawnProfileBullets(
            pool,
            p.x + 10.0f, p.y - 20.0f, 30.0f,
            speed, frame, type, damage
        );
        SpawnProfileBullets(
            pool,
            p.x - 10.0f, p.y - 20.0f, -90.0f,
            speed, frame, type, damage
        );
        SpawnProfileBullets(
            pool,
            p.x + 10.0f, p.y - 20.0f, 90.0f,
            speed, frame, type, damage
        );
    }

    // switch (p.shotType) {
    //     case ShotType::Placeholder: {
    //         break;
    //     }
    //     case ShotType::Homing: {
    //         constexpr float speed = -520.0f;
    //         constexpr float turnRate = 6.0f;   // radians/sec
    //         constexpr float delay = 0.10f;     // fly straight briefly, then curve
    //
    //         SpawnProfileBullets(
    //              pool,
    //              p.x, p.y - 20.0f, 0.0f,
    //              speed, frame, type, damage, {}, turnRate, delay
    //         );
    //
    //         break;
    //     }
    //     case ShotType::Forward: {
    //         break;
    //     }
    //     case ShotType::Spread: {
    //         break;
    //     }
    // }
}

void ExecuteOptionShoot(const Player& p, BulletPool& pool) {
    constexpr int frame = 0;

    const int damage = GetShotTemplate(p.shotType).optionDamage;
    int changedDamage = damage;

    switch (p.shotType) {
        case ShotType::Placeholder: {
            break;
        }
        case ShotType::Homing: {
            constexpr int type = 1;
            constexpr float speed = -420.0f;
            constexpr float turnRate = 8.0f;
            constexpr float delay = 0.15f;

            // Independent power increment (not stacked)
            if (p.power >= 30 && p.power < Config::MAX_POWER) {
                changedDamage += 5;
            }
            else if (p.power == Config::MAX_POWER) {
                changedDamage += 10;
            }

            for (int i = 0; i < p.activeOption; i++) {
                SpawnProfileBullets(
                    pool,
                    p.option[i].x, p.option[i].y, 0.0f, speed,
                    frame, type, damage, {}, turnRate, delay
                );
            }

            break;
        }
        case ShotType::Forward: {
            constexpr int type = 2;
            constexpr float speed = -700.0f;

            if (p.power >= 30 && p.power < Config::MAX_POWER) {
                changedDamage += 5;
            }
            else if (p.power == Config::MAX_POWER) {
                changedDamage += 10;
            }

            for (int i = 0; i < p.activeOption; i++) {
                const float ox = p.option[i].x;
                const float oy = p.option[i].y;

                SpawnProfileBullets(
                    pool,
                    ox, oy, 0.0f, speed,
                    frame, type, damage, {}, 0.0f, 0.0f, true
                );
            }

            break;
        }
        case ShotType::Spread: {
            constexpr int type = 3;
            constexpr float speed = -600.0f;

            for (int i = 0; i < p.activeOption; i++) {
                float spreadVX = (i == 0) ? -50.0f : 50.0f;
                float innerVX = spreadVX + ((i == 0) ? 50.0f : -50.0f);
                float outerVX = spreadVX + ((i == 0) ? -20.0f : 20.0f);

                if (p.power >= 10 && p.power < 30) {
                    SpawnProfileBullets(
                        pool,
                        p.option[i].x, p.option[i].y, 0.0f, speed,
                        frame, type, damage
                    );
                }
                else if (p.power >= 30 && p.power < Config::MAX_POWER) {
                    SpawnProfileBullets(
                        pool,
                        p.option[i].x, p.option[i].y, innerVX, speed,
                        frame, type, damage
                    );
                    SpawnProfileBullets(
                        pool,
                        p.option[i].x, p.option[i].y, outerVX, speed + 100.0f,
                        frame, type, damage
                    );
                }
                else if (p.power == Config::MAX_POWER) {
                    SpawnProfileBullets(
                        pool,
                        p.option[i].x, p.option[i].y, spreadVX - 40.0f, speed + 40.0f,
                        frame, type, damage
                    );
                    SpawnProfileBullets(
                        pool,
                        p.option[i].x, p.option[i].y, spreadVX, speed,
                        frame, type, damage
                    );
                    SpawnProfileBullets(
                        pool,
                        p.option[i].x, p.option[i].y, spreadVX + 40.0f, speed + 40.0f,
                        frame, type, damage
                    );
                }
            }

            break;
        }
    }
}