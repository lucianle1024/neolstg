//
// Created by lucianle1024 on 20/9/26.
//

#ifndef NEOLSTG_BULLETS_DATA_H
#define NEOLSTG_BULLETS_DATA_H

#include <array>
#include <cstdint>
#include <string>

enum class BulletOwner {
    Player,
    Enemy,
};

enum class AngleChangeMode : uint8_t {
    Keep = 0,       // do not change angle
    AimPlayer = 1,  // aim at player pos
    Absolute = 2,   // set to exact angle in radians
    Relative = 3,   // add offset to current angle
};

struct BulletStep {
    // < 0 = keep current
    float delay = -1.0f;
    float newSpeed = -1.0f;
    float newAngle = 0.0f;
    AngleChangeMode angleMode = AngleChangeMode::Keep;
    int newFrame = -1;
    int newType = -1;
    float duration = 0.0f;
    std::string sfx;
    float sfxCooldown = 0.25f;
};

struct BulletPool {
    static constexpr int MAX = 1024;
    static constexpr int MAX_STEPS = 4;
    static constexpr int MAX_PIERCE_HITS = 8;
    int count = 0;
    BulletOwner owner = BulletOwner::Enemy;

    float x[MAX] = {};
    float y[MAX] = {};
    float vx[MAX] = {};
    float vy[MAX] = {};
    float angle[MAX] = {};
    float radius[MAX] = {};
    int frame[MAX] = {};    // horizontal sprite index
    int type[MAX] = {};     // properties
    int damage[MAX] = {};

    float timer[MAX] = {};
    float stepIndex[MAX] = {};
    float stepCount[MAX] = {};
    std::array<BulletStep, MAX_STEPS> steps[MAX] = {};

    float startSpeed[MAX] = {};
    float targetSpeed[MAX] = {};
    float transDuration[MAX] = {};
    float transTimer[MAX] = {};

    uint8_t homing[MAX] = {};
    int homingTarget[MAX] = {};
    float homingTurnRate[MAX] = {};
    float homingDelay[MAX] = {};
    float homingTimer[MAX] = {};

    uint8_t pierce[MAX] = {};
    uint8_t hitCount[MAX] = {};
    int hitIds[MAX_PIERCE_HITS][MAX] = {};
};

struct BulletSpriteInfo {
    float srcX, srcY, frameW, frameH, hitboxR;
};

#endif //NEOLSTG_BULLETS_DATA_H
