//
// Created by lucianle1024 on 12/12/26.
//

#ifndef NEOLSTG_STATS_H
#define NEOLSTG_STATS_H

#include <array>
#include <string>

namespace Stats {
    constexpr int FILE_COUNT = 4;
    const std::string PATH = "data/entity/stats/";

    const std::array<std::string, FILE_COUNT> PATHS = {
        PATH + "player_stats.json",
        PATH + "enemy_stats.json",
        PATH + "shot_stats.json",
        PATH + "bomb_stats.json"
    };

    // Both return false and keep the previous data if a file is invalid
    bool Load(int file);
    bool LoadAll();
}

#endif //NEOLSTG_STATS_H
