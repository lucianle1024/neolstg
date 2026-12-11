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
#include <type_traits>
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

    // names[i] belongs to enum value i + 1 (0 is Placeholder).
    // Only sprite fields are overwritten, so stats set in C++ survive.
    template <size_t N, class Edit, class Fill>
    bool LoadNamed(const json& j, const std::string (&names)[N], Edit edit, Fill fill) {
        using Info = std::remove_reference_t<decltype(edit(1))>;
        std::array<Info, N> staged{};

        for (size_t i = 0; i < N; i++) {
            const json& e = j.at(names[i]);
            Info& info = staged[i];
            info = edit(static_cast<int>(i) + 1);

            info.srcX = e.at("x").get<float>();
            info.srcY = e.at("y").get<float>();
            info.frameW = e.at("w").get<float>();
            info.frameH = e.at("h").get<float>();
            if (info.frameW <= 0.0f || info.frameH <= 0.0f) {
                throw std::runtime_error("bad size: " + names[i]);
            }
            fill(info, e);
        }

        for (size_t i = 0; i < N; i++) edit(static_cast<int>(i) + 1) = staged[i];
        return true;
    }

    float Positive(const json& e, const char* key) {
        const float v = e.at(key).get<float>();
        if (v <= 0.0f) throw std::runtime_error(std::string(key) + " must be positive");
        return v;
    }

    bool Apply(int file, const json& j) {
        const auto none = [](auto&, const json&) {};

        switch (file) {
            case 0: return LoadBullets(j);
            case 1: {
                static const std::string names[] = {"player1"};
                return LoadNamed(j, names, GetPlayerTemplate, [](auto& i, const json& e) {
                    i.hitboxR = Positive(e, "hitbox");
                    i.collectR = Positive(e, "collect");
                });
            }
            case 2: {
                static const std::string names[] = {"entity1"};
                return LoadNamed(j, names, GetEnemyTemplate, [](auto& i, const json& e) {
                    i.frameGap = e.at("gap").get<float>();
                    i.maxFrames = static_cast<int>(Positive(e, "frames"));
                    i.animSpeed = Positive(e, "anim_speed");
                    i.hitboxR = Positive(e, "hitbox");
                });
            }
            case 3: {
                static const std::string names[] = {"power", "score"};
                return LoadNamed(j, names, GetItemTemplate, [](auto& i, const json& e) {
                    i.hitboxR = Positive(e, "hitbox");
                });
            }
            case 4: {
                static const std::string names[] = {"enemy_hit", "enemy_dead", "player_dead"};
                return LoadNamed(j, names, GetVFXTemplate, [](auto& i, const json& e) {
                    const auto sheet = e.at("sheet").get<std::string>();
                    if (sheet != "objects" && sheet != "player") {
                        throw std::runtime_error("unknown sheet: " + sheet);
                    }
                    i.textureIndex = (sheet == "objects") ? 0 : 1;
                    i.maxFrames = static_cast<int>(Positive(e, "frames"));
                    i.animSpeed = Positive(e, "anim_speed");
                    i.vy = e.at("vy").get<float>();
                });
            }
            case 5: {
                static const std::string names[] = {"homing", "forward", "spread"};
                return LoadNamed(j, names, EditShotTemplate, none);
            }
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