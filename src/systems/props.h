//
// Created by lucianle1024 on 11/12/26.
//

#ifndef NEOLSTG_PROPS_H
#define NEOLSTG_PROPS_H

#include <array>
#include <string>

namespace Props {
    constexpr int FILE_COUNT = 6;
    const std::string PATH = "data/entity/props/";

    const std::array<std::string, FILE_COUNT> PATHS = {
        PATH + "bullets_props.json",
        PATH + "player_props.json",
        PATH + "enemy_props.json",
        PATH + "item_props.json",
        PATH + "vfx_props.json",
        PATH + "shot_props.json",
    };

    // Both return false and keep the previous data if a file is invalid
    bool Load(int file); // index into PATHS
    bool LoadAll();
}

#endif //NEOLSTG_PROPS_H
