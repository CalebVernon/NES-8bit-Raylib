#include "player.h"

// Spawn player at given coordinates
Player SpawnPlayer(float x, float y) {
    Player player;
    player.position = (Vector2){ x, y };
    player.width = 16.0f;
    player.height = 16.0f;
    player.color = RED; // default color
    player.speed = 2.0f; // default movement speed
    return player;
}

// Draw the player as a rectangle
void DrawPlayer(Player* player) {
    DrawRectangle(
        (int)player->position.x,
        (int)player->position.y,
        (int)player->width,
        (int)player->height,
        player->color
    );
}

// Update player movement
void UpdatePlayer(Player* player) {
    // WASD movement
    if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP))    player->position.y -= player->speed;
    if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN))  player->position.y += player->speed;
    if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))  player->position.x -= player->speed;
    if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) player->position.x += player->speed;
}
