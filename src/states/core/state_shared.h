//
// Created by lucianle1024 on 17/10/26.
//

#ifndef NEOLSTG_STATE_SHARED_H
#define NEOLSTG_STATE_SHARED_H

#include <raylib.h>
#include <string>
#include <vector>
#include "../../systems/assets.h"

namespace StateShared {
    bool UpdateSelection(int& selectedIndex, size_t optionCount, Assets& assets);

    void DrawOption(
        Font customFont,
        const std::string& title,
        Color titleColor,
        const std::vector<std::string>& options,
        int selectedIndex,

        // = -1.0f ? auto-center : X
        float centerX,
        float columnX,
        float titleX,

        float titleY,
        float optionStartY,
        float itemSpacing,
        float titleFontSize,
        float optionFontSize
    );
}

#endif //NEOLSTG_STATE_SHARED_H
