//
// Created by lucianle1024 on 11/12/26.
//

#ifndef NEOLSTG_PROPS_H
#define NEOLSTG_PROPS_H

#include <array>
#include <string>

namespace Props {
    constexpr int FILE_COUNT = 6;

    const std::array<std::string, FILE_COUNT> PATHS = {
        "props/bullets.json",
        "props/player.json",
        "props/enemy.json",
        "props/item.json",
        "props/vfx.json",
        "props/shot.json",
    };

    // Both return false and keep the previous data if a file is invalid
    bool Load(int file); // index into PATHS
    bool LoadAll();
}

#endif //NEOLSTG_PROPS_H
