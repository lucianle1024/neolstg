//
// Created by lucianle1024 on 16/8/26.
//

#ifndef NEOLSTG_COMPONENTS_HPP
#define NEOLSTG_COMPONENTS_HPP
#include <raylib.h>

struct Position {
    float x = 0.0f;
    float y = 0.0f;
};

struct Velocity {
    float vx = 0.0f;
    float vy = 0.0f;
};

struct Hitbox {
    float radius = 4.0f;
};

struct Sprite {
    Texture2D* sheet = nullptr;
    int frameIndex = 0;
    float frameWidth = 32.0f;
    float frameHeight = 48.0f;
};

struct DespawnOutOfBounds {
    float padding = 0.0f; // Distance outside the canvas before it despawns
};

struct Lifetime {
    float timer = 0.0f; // Counts down to 0, then despawns
};

struct PlayerTag {};
struct EnemyTag {};
struct BulletTag {};

#endif //NEOLSTG_COMPONENTS_HPP
