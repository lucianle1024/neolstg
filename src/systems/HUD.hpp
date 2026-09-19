//
// Created by lucianle1024 on 28/8/26.
//

#ifndef NEOLSTG_HUD_HPP
#define NEOLSTG_HUD_HPP
#include "../entities/Player.hpp"

void DrawHUD(const Player& p, Font custom_font);
void AlwaysDrawHUD(Font custom_font);

#endif //NEOLSTG_HUD_HPP
