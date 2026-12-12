//
// Created by lucianle1024 on 12/12/26.
//

#include "stats.h"
#include "data.h"
#include "../entities/player.h"
#include "../entities/enemy.h"
#include "../entities/shot.h"
#include "../entities/bomb.h"

#include <iostream>

using json = nlohmann::json;
using DataUtil::Positive;
using DataUtil::PositiveInt;
using DataUtil::NonNegativeInt;
using DataLoader::LoadFile;

namespace {
    bool LoadPlayer(const json& j) {
        PlayerTemplateInfo info = GetPlayerTemplate(1);
        const json& e = j.at("player1");

        info.moveSpeed = Positive(e, "move_speed");
        info.focusSpeed = Positive(e, "focus_speed");
        info.hitboxR = Positive(e, "hitbox");
        info.collectR = Positive(e, "collect");

        if (info.focusSpeed > info.moveSpeed) {
            std::cerr << "[Stats] warning: focus_speed is higher than move_speed\n";
        }

        GetPlayerTemplate(1) = info;
        return true;
    }

    bool LoadEnemies(const json& j) {
        EnemyTemplateInfo info = GetEnemyTemplate(1);
        const json& e = j.at("entity1");

        info.maxHP = PositiveInt(e, "max_hp");
        info.scoreValue = NonNegativeInt(e, "score");
        info.hitboxR = Positive(e, "hitbox");

        GetEnemyTemplate(1) = info;
        return true;
    }

    bool LoadShots(const json& j) {
        const std::string_view names[] = {"homing", "forward", "spread"};
        ShotTemplateInfo staged[3];

        for (int i = 0; i < 3; i++) {
            ShotTemplateInfo& info = staged[i];
            info = EditShotTemplate(i + 1);
            const json& e = j.at(std::string(names[i]));

            info.mainDamage = PositiveInt(e, "main");
            info.optionDamage = PositiveInt(e, "option");
            info.fireRate = Positive(e, "fire_rate");
        }

        for (int i = 0; i < 3; i++) {
            EditShotTemplate(i + 1) = staged[i];
        }
        return true;
    }

    bool LoadBombs(const json& j) {
        BombTemplateInfo info = GetBombTemplate(1);
        const json& e = j.at("bomb1");

        info.duration = Positive(e, "duration");
        info.tickRate = Positive(e, "tick_rate");
        info.damage = PositiveInt(e, "damage");
        info.clearBullets = e.at("clear_bullets").get<bool>();

        GetBombTemplate(1) = info;
        return true;
    }

    bool Apply(int file, const json& j) {
        switch (file) {
            case 0: return LoadPlayer(j);
            case 1: return LoadEnemies(j);
            case 2: return LoadShots(j);
            case 3: return LoadBombs(j);
            default: return false;
        }
    }
}

namespace Stats {
    bool Load(int file) {
        if (file < 0 || file >= FILE_COUNT) return false;
        return LoadFile(PATHS[file], "Stats", [file](const json& j) {
            return Apply(file, j);
        });
    }

    bool LoadAll() {
        bool ok = true;
        for (int i = 0; i < FILE_COUNT; i++) ok = Load(i) && ok;
        return ok;
    }
}