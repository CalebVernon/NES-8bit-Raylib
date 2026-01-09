#include "player.h"

#define GRAVITY 0.4f
#define JUMP_FORCE -7.5f
#define MAX_FALL_SPEED 10.0f

static bool IsSolidTile(Level* level, int tileX, int tileY) {
    if (tileX < 0 || tileX >= LEVEL_WIDTH ||
        tileY < 0 || tileY >= LEVEL_HEIGHT)
        return false;

    return level->tiles[tileY][tileX] >= 0;
}

Player SpawnPlayer(float x, float y) {
    Player player;
    player.position = (Vector2){ x, y };
    player.velocity = (Vector2){ 0, 0 };
    player.width = 16.0f;
    player.height = 16.0f;
    player.speed = 2.0f;
    player.onGround = false;
    player.color = RED;
    return player;
}

void UpdatePlayer(Player* player, Level* level) {
    // -------- Horizontal movement --------
    if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))
        player->position.x -= player->speed;

    if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT))
        player->position.x += player->speed;

    // -------- Jump --------
    if (player->onGround && IsKeyPressed(KEY_SPACE)) {
        player->velocity.y = JUMP_FORCE;
        player->onGround = false;
    }

    // -------- Gravity --------
    player->velocity.y += GRAVITY;
    if (player->velocity.y > MAX_FALL_SPEED)
        player->velocity.y = MAX_FALL_SPEED;

    player->position.y += player->velocity.y;

    // -------- Vertical collision --------
    int leftTile   = (int)(player->position.x / TILE_SIZE);
    int rightTile  = (int)((player->position.x + player->width - 1) / TILE_SIZE);
    int bottomTile = (int)((player->position.y + player->height) / TILE_SIZE);

    if (IsSolidTile(level, leftTile, bottomTile) ||
        IsSolidTile(level, rightTile, bottomTile)) {

        player->position.y = bottomTile * TILE_SIZE - player->height;
        player->velocity.y = 0;
        player->onGround = true;
    } else {
        player->onGround = false;
    }
}

void DrawPlayer(Player* player) {
    DrawRectangle(
        (int)player->position.x,
        (int)player->position.y,
        (int)player->width,
        (int)player->height,
        player->color
    );
}
