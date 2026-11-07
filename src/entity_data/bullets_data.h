//
// Created by lucianle1024 on 20/9/26.
//

#ifndef NEOLSTG_BULLETS_DATA_H
#define NEOLSTG_BULLETS_DATA_H

enum class BulletOwner {
    Player,
    Enemy,
};

struct BulletPool {
    static constexpr int MAX = 1024;
    int count = 0;
    BulletOwner owner = BulletOwner::Enemy;

    float x[MAX] = {};
    float y[MAX] = {};
    float vx[MAX] = {};
    float vy[MAX] = {};
    float radius[MAX] = {};
    int frame[MAX] = {};    // horizontal sprite index
    int type[MAX] = {};     // properties
};

struct BulletSpriteInfo {
    float srcX, srcY, frameW, frameH, hitboxR;
    int damage;
};

#endif //NEOLSTG_BULLETS_DATA_H
