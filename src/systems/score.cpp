//
// Created by lucianle1024 on 12/10/26.
//

#include "score.h"
#include <fstream>
#include <algorithm>
#include <iostream>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

void ScoreSystem::Init() {
    Load();
}

void ScoreSystem::Load() {
    std::ifstream file(saveFilePath);

    if (!file.is_open()) {
        leaderboard = {
            {"AAA", 0, "Stage 1"},
        };

        highScore = leaderboard.front().score;
        Save();
        return;
    }

    try {
        json data = json::parse(file);
        highScore = data.value("highscore", 0);
        leaderboard.clear();

        if (data.contains("records") && data["records"].is_array()) {
            for (const auto& stats : data["records"]) {
                ScoreEntry entry;
                entry.name = stats.value("name", "AAA");
                entry.score = stats.value("score", 0);
                entry.stage = stats.value("stage", "Stage 1");
                entry.type = stats.value("type", "Homing");
                leaderboard.push_back(entry);
            }
        }

        if (!leaderboard.empty() && leaderboard.front().score > highScore) {
            highScore = leaderboard.front().score;
        }
    }
    catch (const json::parse_error& e) {
        std::cerr << "Failed to parse " << saveFilePath << ": " << e.what() << "\n";
    }
}

void ScoreSystem::Save() const {
    json data;
    data["highscore"] = highScore;
    json recordsArray = json::array();

    for (const auto& entry : leaderboard) {
        recordsArray.push_back({
            {"name", entry.name},
            {"score", entry.score},
            {"stage", entry.stage},
            {"type", entry.type},
        });
    }
    data["records"] = recordsArray;

    std::ofstream file(saveFilePath);
    if (file.is_open()) {
        file << data.dump(4);
    }
}

void ScoreSystem::CheckHighScore(int currentScore) {
    if (currentScore > highScore) {
        highScore = currentScore;
    }
}

void ScoreSystem::SubmitRecord(
    const std::string& name,
    int score,
    const std::string& stage,
    const std::string& type
) {
    CheckHighScore(score);
    leaderboard.push_back({name, score, stage, type});

    // Sort descending by score
    std::sort(leaderboard.begin(), leaderboard.end(),
        [](const ScoreEntry& a, const ScoreEntry& b) {
        return a.score > b.score;
    });

    if (leaderboard.size() > MAX_RECORDS) {
        leaderboard.resize(MAX_RECORDS);
    }

    Save();
}