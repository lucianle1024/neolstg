//
// Created by lucianle1024 on 13/10/26.
//

#include "bg.h"

void LoadBG(BG& bg, const std::string& name, const Texture2D& texture, float scrollSpeed, bool loop) {
    bg.map = texture;
    bg.name = name;
    bg.scrollSpeed = scrollSpeed;
    bg.loop = loop;
    bg.mapPxH = static_cast<float>(bg.map.height);
    bg.scrollY = 0.0f;
    bg.loaded = true;
}

void UnloadBG(BG& bg) {

    bg.loaded = false;
}

const std::string& GetBGName(const BG& bg) {
    static constexpr std::string NONE = "none";
    if (!bg.loaded) return NONE;
    return bg.name;
}

void UpdateBG(BG& bg, float dt) {
    if (!bg.loaded) return;

    bg.scrollY += bg.scrollSpeed * dt;

    if (bg.loop && bg.scrollY >= bg.mapPxH) {
        bg.scrollY -= bg.mapPxH;
    }
}

void DrawBG(const BG& bg) {
    if (!bg.loaded) return;

    auto imgW = static_cast<float>(bg.map.width);
    auto imgH = static_cast<float>(bg.map.height);

    Rectangle src = {.x = 0.0f, .y = 0.0f, .width = imgW, .height = imgH};

    // Copy 1: main image, scrolls downward as scrollY increases
    Rectangle dst1 = {.x = 0.0f, .y = bg.scrollY, .width = imgW, .height = imgH};

    // Copy 2: sits one image-height below copy 1.
    // As copy 1 exits the top of the screen, copy 2 fills in from the bottom.
    Rectangle dst2 = {.x = 0.0f, .y = bg.scrollY - bg.mapPxH, .width = imgW, .height = imgH};
    DrawTexturePro(bg.map, src, dst1, {0, 0}, 0.0f, WHITE);

    if (bg.loop) {
        DrawTexturePro(bg.map, src, dst2, {0, 0}, 0.0f, WHITE);
    }
}