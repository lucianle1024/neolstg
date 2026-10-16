//
// Created by lucianle1024 on 26/8/26.
//

#ifndef NEOLSTG_VFX_H
#define NEOLSTG_VFX_H

#include <raylib.h>
#include "../entity_data/vfx_data.h"

const VFXTemplateInfo& GetVFXTemplate(int index);
void SpawnVFX(VFXPool& pool, VFXType type, float x, float y);
void RemoveVFX(VFXPool& pool, int i);
void UpdateVFX(VFXPool& pool, float dt);
void DrawVFX(VFXPool& pool, Texture2D& objectsSheet, Texture2D& playerSheet);
inline void ClearVFX(VFXPool& pool) {pool.count = 0;}

#endif //NEOLSTG_VFX_H
