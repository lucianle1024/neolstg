//
// Created by lucianle1024 on 18/9/26.
//

#ifndef NEOLSTG_SHOT_DATA_H
#define NEOLSTG_SHOT_DATA_H

enum class ShotType {
    Placeholder,
    Homing,
    Forward,
    Spread,
};

struct ShotTemplateInfo {
    float srcX, srcY, frameW, frameH;
    int mainDamage, optionDamage;
    float fireRate;
};

struct Shot {
    float x = 0.0f;
    float y = 0.0f;
};

#endif //NEOLSTG_SHOT_DATA_H
