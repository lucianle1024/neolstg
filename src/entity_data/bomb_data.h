//
// Created by lucianle1024 on 20/9/26.
//

#ifndef NEOLSTG_BOMB_DATA_H
#define NEOLSTG_BOMB_DATA_H

enum class BombType {
    Placeholder,
    Bomb1
};

struct BombTemplateInfo {
    float duration, tickRate;
    int damage;
    bool clearBullets;
};

struct Bomb {
    BombType type = BombType::Placeholder;
    bool active = false;
    float timer = 0.0f;
    float tick = 0.0f;
};

#endif //NEOLSTG_BOMB_DATA_H
