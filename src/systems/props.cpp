//
// Created by lucianle1024 on 11/12/26.
//

#include "props.h"
#include "../entities/bullets.h"
#include "../entities/player.h"
#include "../entities/enemy.h"
#include "../entities/item.h"
#include "../entities/vfx.h"
#include "../entities/shot.h"

#include <nlohmann/json.hpp>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

using json = nlohmann::json;

namespace {
    struct BulletTable {
        std::vector<std::string> names;
        std::vector<BulletSpriteInfo> sprites;
    };

    BulletTable playerBullets;
    BulletTable enemyBullets;

    // Used for out-of-range types (e.g. a typo in a Lua pattern)
    const BulletSpriteInfo fallback = {0.0f, 96.0f, 16.0f, 16.0f, 4.0f};

    BulletTable ParseTable(const json& list) {
        if (!list.is_array() || list.empty()) {
            throw std::runtime_error("expected a non-empty array");
        }

        BulletTable table;
        for (const auto& e : list) {
            const auto name = e.at("name").get<std::string>();
            for (const auto& other : table.names) {
                if (other == name) throw std::runtime_error("duplicate name: " + name);
            }

            const BulletSpriteInfo info = {
                e.at("x").get<float>(),
                e.at("y").get<float>(),
                e.at("w").get<float>(),
                e.at("h").get<float>(),
                e.at("hitbox").get<float>()
            };

            if (info.frameW <= 0.0f || info.frameH <= 0.0f || info.hitboxR <= 0.0f) {
                throw std::runtime_error("w, h and hitbox must be positive: " + name);
            }

            table.names.push_back(name);
            table.sprites.push_back(info);
        }
        return table;
    }

    // A reload may edit or append entries, but never remove or reorder them
    void CheckIndices(const BulletTable& oldTable, const BulletTable& newTable) {
        for (size_t i = 0; i < oldTable.names.size(); i++) {
            if (i >= newTable.names.size() || newTable.names[i] != oldTable.names[i]) {
                throw std::runtime_error("entry removed or moved: " + oldTable.names[i]);
            }
        }
    }

    const BulletSpriteInfo& Get(const BulletTable& table, int type) {
        if (type < 0 || type >= static_cast<int>(table.sprites.size())) return fallback;
        return table.sprites[type];
    }

    bool LoadBullets(const json& j) {
        BulletTable newPlayer = ParseTable(j.at("player"));
        BulletTable newEnemy = ParseTable(j.at("enemy"));

        CheckIndices(playerBullets, newPlayer);
        CheckIndices(enemyBullets, newEnemy);

        playerBullets = std::move(newPlayer);
        enemyBullets = std::move(newEnemy);
        return true;
    }

    float Positive(const json& e, const std::string_view key) {
        const float v = e.at(key).get<float>();
        if (v <= 0.0f) throw std::runtime_error(std::string(key) + " must be positive");
        return v;
    }

    void ReadRect(const json& e, float& x, float& y, float& w, float& h) {
        x = e.at("x").get<float>();
        y = e.at("y").get<float>();
        w = Positive(e, "w");
        h = Positive(e, "h");
    }

    // Enum value 0 is Placeholder, so entries start at 1.
    // Each loader fills copies first and assigns only if nothing threw.
    bool LoadPlayer(const json& j) {
        PlayerTemplateInfo info = GetPlayerTemplate(1);
        const json& e = j.at("player1");

        ReadRect(e, info.srcX, info.srcY, info.frameW, info.frameH);
        info.hitboxR = Positive(e, "hitbox");
        info.collectR = Positive(e, "collect");

        GetPlayerTemplate(1) = info;
        return true;
    }

    bool LoadEnemies(const json& j) {
        EnemyTemplateInfo info = GetEnemyTemplate(1);
        const json& e = j.at("entity1");

        ReadRect(e, info.srcX, info.srcY, info.frameW, info.frameH);
        info.frameGap = e.at("gap").get<float>();
        info.maxFrames = static_cast<int>(Positive(e, "frames"));
        info.animSpeed = Positive(e, "anim_speed");
        info.hitboxR = Positive(e, "hitbox");

        GetEnemyTemplate(1) = info;
        return true;
    }

    bool LoadItems(const json& j) {
        const std::string_view names[] = {"power", "score"};
        ItemTemplateInfo staged[2];

        for (int i = 0; i < 2; i++) {
            ItemTemplateInfo& info = staged[i];
            info = GetItemTemplate(i + 1);
            const json& e = j.at(names[i]);

            ReadRect(e, info.srcX, info.srcY, info.frameW, info.frameH);
            info.hitboxR = Positive(e, "hitbox");
        }

        for (int i = 0; i < 2; i++) {
            GetItemTemplate(i + 1) = staged[i];
        }
        return true;
    }

    bool LoadVFX(const json& j) {
        const std::string_view names[] = {"enemy_hit", "enemy_dead", "player_dead"};
        VFXTemplateInfo staged[3];

        for (int i = 0; i < 3; i++) {
            VFXTemplateInfo& info = staged[i];
            info = GetVFXTemplate(i + 1);
            const json& e = j.at(names[i]);

            ReadRect(e, info.srcX, info.srcY, info.frameW, info.frameH);
            const std::string sheet = e.at("sheet").get<std::string>();
            if (sheet != "objects" && sheet != "player") {
                throw std::runtime_error("unknown sheet: " + sheet);
            }
            info.textureIndex = (sheet == "objects") ? 0 : 1;
            info.maxFrames = static_cast<int>(Positive(e, "frames"));
            info.animSpeed = Positive(e, "anim_speed");
            info.vy = e.at("vy").get<float>();
        }

        for (int i = 0; i < 3; i++) {
            GetVFXTemplate(i + 1) = staged[i];
        }
        return true;
    }

    bool LoadShots(const json& j) {
        const std::string_view names[] = {"homing", "forward", "spread"};
        ShotTemplateInfo staged[3];

        for (int i = 0; i < 3; i++) {
            ShotTemplateInfo& info = staged[i];
            info = EditShotTemplate(i + 1);
            ReadRect(j.at(names[i]), info.srcX, info.srcY, info.frameW, info.frameH);
        }

        for (int i = 0; i < 3; i++) {
            EditShotTemplate(i + 1) = staged[i];
        }
        return true;
    }

    bool Apply(int file, const json& j) {
        switch (file) {
            case 0: return LoadBullets(j);
            case 1: return LoadPlayer(j);
            case 2: return LoadEnemies(j);
            case 3: return LoadItems(j);
            case 4: return LoadVFX(j);
            case 5: return LoadShots(j);
            default: return false;
        }
    }
}

namespace Props {
    bool Load(int file) {
        if (file < 0 || file >= FILE_COUNT) return false;
        const std::string& path = PATHS[file];

        std::ifstream stream(path);
        if (!stream.is_open()) {
            std::cerr << "[SpriteRegistry] Cannot open " << path << "\n";
            return false;
        }

        try {
            return Apply(file, json::parse(stream));
        }
        catch (const std::exception& e) {
            std::cerr << "[SpriteRegistry] " << path << ": " << e.what() << "\n";
            return false;
        }
    }

    bool LoadAll() {
        bool ok = true;
        for (int i = 0; i < FILE_COUNT; i++) ok = Load(i) && ok;
        return ok;
    }
}

const BulletSpriteInfo& GetPlayerBulletSprite(int type) {
    return Get(playerBullets, type);
}

const BulletSpriteInfo& GetEnemyBulletSprite(int type) {
    return Get(enemyBullets, type);
}