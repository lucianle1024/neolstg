//
// Created by lucianle1024 on 17/10/26.
//

#include "../core/state_shared.h"
#include "../../systems/config.h"

namespace StateShared {
    bool UpdateSelection(int& selectedIndex, size_t optionCount, Assets& assets) {
        if (optionCount == 0) return false;

        bool changed = false;

        if (IsKeyPressed(KEY_DOWN)) {
            selectedIndex = (selectedIndex + 1) % static_cast<int>(optionCount);
            changed = true;
        }

        if (IsKeyPressed(KEY_UP)) {
            selectedIndex = (selectedIndex - 1
                + static_cast<int>(optionCount))
                % static_cast<int>(optionCount);
            changed = true;
        }

        if (changed) {
            assets.PlaySFX("select");
        }

        if (IsKeyPressed(KEY_ESCAPE)) {
            assets.PlaySFX("cancel");
        }

        if (IsKeyPressed(KEY_Z)) {
            assets.PlaySFX("ok");
        }

        return changed;
    }

    void DrawOption(
        Font customFont,
        const std::string& title,
        Color titleColor,
        const std::vector<std::string>& options,
        int selectedIndex,
        float centerX,
        float columnX,
        float titleX,
        float titleY,
        float optionStartY,
        float itemSpacing,
        float titleFontSize,
        float optionFontSize
    ) {
        float finalCenter = (centerX < 0.0f) ? (Config::CANVAS_W / 2.0f) : centerX;

        // Title
        if (!title.empty()) {
            // If -1.0f, calculate screen center automatically
            if (titleX < 0.0f) {
                Vector2 titleSize = MeasureTextEx(
                    customFont,
                    title.c_str(),
                    titleFontSize,
                    1.0f
                );
                titleX = finalCenter - (titleSize.x / 2.0f);
            }

            DrawTextEx(
                customFont,
                title.c_str(),
                {titleX, titleY},
                titleFontSize,
                1.0f,
                titleColor
            );
        }

        // Options
        for (size_t i = 0; i < options.size(); i++) {
            float itemX = columnX;
            float itemY = optionStartY + (static_cast<float>(i) * itemSpacing);

            if (columnX < 0.0f) {
                Vector2 optionSize = MeasureTextEx(
                    customFont,
                    options[i].c_str(),
                    optionFontSize,
                    1.0f
                );
                itemX = finalCenter - (optionSize.x / 2.0f);
            }

            if (static_cast<int>(i) == selectedIndex) {
                // Selected cursor
                // DrawTextEx(
                //     customFont,
                //     ">",
                //     {itemX - 24.0f, itemY},
                //     optionFontSize,
                //     1.0f,
                //     YELLOW
                // );

                // Selected
                DrawTextEx(
                    customFont,
                    options[i].c_str(),
                    {itemX, itemY},
                    optionFontSize,
                    1.0f,
                    YELLOW
                );
            }
            else {
                // Not selected
                DrawTextEx(
                    customFont,
                    options[i].c_str(),
                    {itemX, itemY},
                    optionFontSize,
                    1.0f,
                    GRAY
                );
            }
        }
    }
}
