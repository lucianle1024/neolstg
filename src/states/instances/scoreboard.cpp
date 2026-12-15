//
// Created by lucianle1024 on 26/10/26.
//

#include <raylib.h>
#include <string>
#include "scoreboard.h"
#include "../core/game_manager.h"
#include "../../systems/config.h"

void Scoreboard::Enter() {
    scoreSystem.Load();
}

void Scoreboard::Update(float dt, GameManager& gm) {
    if (IsKeyPressed(KEY_Z) || IsKeyPressed(KEY_X) || IsKeyPressed(KEY_ESCAPE)) {
        assets.PlaySFX("cancel");
        gm.RequestMode(GameMode::Menu);
    }
}

void Scoreboard::Draw() {
    Font customFont = assets.GetFont("custom_font_0");
    const float fontSize = 16.0f;
    const float spacing = 1.0f;

    // Title
    const std::string title = "Scoreboard (W.I.P | Autosave)";
    Vector2 titleSize = MeasureTextEx(customFont, title.c_str(), fontSize, spacing);
    float titleX = (Config::CANVAS_W - titleSize.x) / 2.0f;
    DrawTextEx(customFont, title.c_str(), { titleX, 60.0f }, fontSize, spacing, WHITE);

    // Column header
    const float colRank = 40.0f;
    const float colName = 100.0f;
    const float colScore = 200.0f;
    const float colStage = 350.0f;
    const float colType = 500.0f;
    const float headerY = 100.0f;
    const Color headerColor = YELLOW;

    DrawTextEx(customFont, "RANK", { colRank,  headerY }, fontSize, spacing, headerColor);
    DrawTextEx(customFont, "NAME", { colName,  headerY }, fontSize, spacing, headerColor);
    DrawTextEx(customFont, "SCORE", { colScore, headerY }, fontSize, spacing, headerColor);
    DrawTextEx(customFont, "STAGE", { colStage, headerY }, fontSize, spacing, headerColor);
    DrawTextEx(customFont, "TYPE", { colType, headerY }, fontSize, spacing, headerColor);

    // Divider line
    // DrawLineEx(
    //     { 30.0f, headerY + 20.0f },
    //     { Config::CANVAS_W - 30.0f, headerY + 20.0f },
    //     1.0f,
    //     GRAY
    // );

    // Rows
    const float rowStartY = 130.0f;
    const float rowSpacing = 20.0f;

    for (int i = 0; i < scoreSystem.leaderboard.size(); i++) {
        const ScoreEntry& entry = scoreSystem.leaderboard[i];
        float rowY = rowStartY + static_cast<float>(i) * rowSpacing;\
        auto rowColor = WHITE;
        //Color rowColor = (i == 0) ? YELLOW : WHITE;  // Highlight top score


        // Rank
        DrawTextEx(
            customFont,
            TextFormat("%d.", i + 1),
            { colRank, rowY },
            fontSize,
            spacing,
            rowColor
        );

        // Name
        DrawTextEx(
            customFont,
            entry.name.c_str(),
            { colName, rowY },
            fontSize,
            spacing,
            rowColor
        );

        // Score
        DrawTextEx(
            customFont,
            TextFormat("%09d", entry.score),
            { colScore, rowY },
            fontSize,
            spacing,
            rowColor
        );

        // Stage
        DrawTextEx(
            customFont,
            entry.stage.c_str(),
            { colStage, rowY },
            fontSize,
            spacing,
            rowColor
        );

        // Type
        DrawTextEx(
            customFont,
            entry.type.c_str(),
            { colType, rowY },
            fontSize,
            spacing,
            rowColor
        );
    }

    // Footer hint
    // const std::string hint = "[Z / ESC]  Back";
    // Vector2 hintSize = MeasureTextEx(customFont, hint.c_str(), fontSize, spacing);
    // DrawTextEx(
    //     customFont,
    //     hint.c_str(),
    //     { (Config::CANVAS_W - hintSize.x) / 2.0f, Config::CANVAS_H - 40.0f },
    //     fontSize,
    //     spacing,
    //     DARKGRAY
    // );
}
