//
// Created by lucianle1024 on 12/10/26.
//

#ifndef NEOLSTG_SCORE_H
#define NEOLSTG_SCORE_H

#include <string>
#include <vector>

struct ScoreEntry {
    std::string name;
    int score;
    std::string stage;
    std::string type;
};

class ScoreSystem {
private:
    std::string saveFilePath = "data/system/score.json";

public:
    int highScore = 0;
    std::vector<ScoreEntry> leaderboard;
    static constexpr size_t MAX_RECORDS = 10;

    void Init();
    void Load();
    void Save() const;

    void CheckHighScore(int currentScore);

    void SubmitRecord(
        const std::string& name,
        int score,
        const std::string& stage,
        const std::string& type
    );
};

#endif //NEOLSTG_SCORE_H
