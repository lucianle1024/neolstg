//
// Created by lucianle1024 on 12/9/26.
//

#ifndef NEOLSTG_CONFIG_H
#define NEOLSTG_CONFIG_H

struct Config {
    // static constexpr float CANVAS_W = 640.0f;
    // static constexpr float CANVAS_H = 480.0f;
    //
    // static constexpr float AREA_W = 384.0f;
    // static constexpr float AREA_H = 448.0f;

    static constexpr float CANVAS_W = 640.0f;
    static constexpr float CANVAS_H = 400.0f;

    static constexpr float AREA_W = 384.0f;
    static constexpr float AREA_H = 368.0f;

    static constexpr float AREA_OFFSET_X = 32.0f;
    static constexpr float AREA_OFFSET_Y = 16.0f;

    static constexpr float PLAYER_SPAWN_Y = AREA_H - 24.0f;

    static constexpr int MAX_POWER = 50;
};

#endif //NEOLSTG_CONFIG_H
