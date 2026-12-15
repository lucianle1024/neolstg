//
// Created by lucianle1024 on 18/9/26.
//

#ifndef NEOLSTG_SHOT_H
#define NEOLSTG_SHOT_H

#include <raylib.h>
#include "player.h"
#include "bullets.h"

ShotTemplateInfo& GetShotTemplate(ShotType type);
ShotTemplateInfo& EditShotTemplate(int index);
std::string GetShotTypeName(ShotType type);
void UpdateShot(Player& p, float dt);
void DrawShot(const Player& p, Texture2D& sheet);
void ExecuteMainShoot(const Player& p, BulletPool& pool);
void ExecuteOptionShoot(const Player& p, BulletPool& pool);

#endif //NEOLSTG_SHOT_H
