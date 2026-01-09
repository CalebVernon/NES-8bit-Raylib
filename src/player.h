#ifndef PLAYER_H
#define PLAYER_H

#include "raylib.h"
#include "level_builder.h"
#include <stdbool.h>

typedef struct {
    Vector2 position;
    Vector2 velocity;
    float width;
    float height;
    float speed;
    bool onGround;
    Color color;
} Player;

Player SpawnPlayer(float x, float y);
void UpdatePlayer(Player* player, Level* level);
void DrawPlayer(Player* player);

#endif
