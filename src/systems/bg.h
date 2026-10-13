//
// Created by lucianle1024 on 13/10/26.
//

#ifndef NEOLSTG_BG_H
#define NEOLSTG_BG_H

#include <raylib.h>

struct BG {
    Texture2D map = {};

    float scrollY = 0.0f;
    float scrollSpeed = 0.0f;
    float mapPxH = 0.0f;

    bool loop = true;
    bool loaded = false;
};

void LoadBG(BG& bg, const Texture2D& texture, float scrollSpeed, bool loop);
void UnloadBG(BG& bg); // optional, handled by assets system
void UpdateBG(BG& bg, float dt);
void DrawBG(const BG& bg);

#endif //NEOLSTG_BG_H
