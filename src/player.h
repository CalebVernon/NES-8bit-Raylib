#ifndef PLAYER_H
#define PLAYER_H

#include "raylib.h"

// Player structure
typedef struct {
    Vector2 position;   // Player position in pixels
    float width;        // Player width
    float height;       // Player height
    Color color;        // Player color
    float speed;        // Movement speed in pixels per frame
} Player;

// Create a new player at a given position
Player SpawnPlayer(float x, float y);

// Draw the player
void DrawPlayer(Player* player);

// Update player movement
void UpdatePlayer(Player* player);

#endif
