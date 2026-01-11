#include "player.h"
#include "tile_reader.h"
#include <math.h>

// --- Physics Constants ---
#define GRAVITY         0.25f
#define FALL_GRAVITY    0.45f  // Heavier gravity when falling or releasing jump
#define MAX_FALL_SPEED  4.5f
#define JUMP_SPEED      -5.5f
#define MIN_JUMP_SPEED  -2.0f

#define MAX_WALK_SPEED  1.8f
#define MAX_RUN_SPEED   3.2f
#define WALK_ACCEL      0.08f
#define RUN_ACCEL       0.12f
#define FRICTION        0.10f
#define SKID_DECEL      0.25f

// --- Animation Constants ---
#define ANIM_WALK_SPEED 0.12f
#define ANIM_RUN_SPEED  0.22f

#define FRAME_IDLE      0
#define FRAME_CROUCH    1
#define FRAME_WALK_1    2
#define FRAME_WALK_2    3
#define FRAME_WALK_3    4
#define FRAME_JUMP      6
#define TOTAL_PLAYER_FRAMES 7

// --- Helper Functions ---

static bool IsSolidTile(Level* level, int tileX, int tileY) {
    if (tileX < 0 || tileX >= LEVEL_WIDTH || tileY < 0 || tileY >= LEVEL_HEIGHT)
        return false;
    return level->tiles[tileY][tileX] >= 0;
}

void HandleHorizontalCollision(Player* p, Level* level) {
    int topTile    = (int)(p->position.y / TILE_SIZE);
    int bottomTile = (int)((p->position.y + p->height - 1) / TILE_SIZE);

    if (p->velocity.x > 0) { // Moving Right
        int rightTile = (int)((p->position.x + p->width) / TILE_SIZE);
        bool collision = false;
        for (int y = topTile; y <= bottomTile; y++) {
            if (IsSolidTile(level, rightTile, y)) {
                collision = true;
                break;
            }
        }
        if (collision) {
            p->position.x = rightTile * TILE_SIZE - p->width;
            p->velocity.x = 0;
        }
    } 
    else if (p->velocity.x < 0) { // Moving Left
        int leftTile = (int)(p->position.x / TILE_SIZE);
        bool collision = false;
        for (int y = topTile; y <= bottomTile; y++) {
            if (IsSolidTile(level, leftTile, y)) {
                collision = true;
                break;
            }
        }
        if (collision) {
            p->position.x = (leftTile + 1) * TILE_SIZE;
            p->velocity.x = 0;
        }
    }
}

void HandleVerticalCollision(Player* p, Level* level) {
    int leftTile = (int)(p->position.x / TILE_SIZE);
    int rightTile = (int)((p->position.x + p->width - 1) / TILE_SIZE);

    if (p->velocity.y > 0) { // Falling
        int bottomTile = (int)((p->position.y + p->height) / TILE_SIZE);
        if (IsSolidTile(level, leftTile, bottomTile) || IsSolidTile(level, rightTile, bottomTile)) {
            p->position.y = bottomTile * TILE_SIZE - p->height;
            p->velocity.y = 0;
            p->onGround = true;
        } else {
            p->onGround = false;
        }
    } 
    else if (p->velocity.y < 0) { // Jumping
        int topTile = (int)(p->position.y / TILE_SIZE);
        if (IsSolidTile(level, leftTile, topTile) || IsSolidTile(level, rightTile, topTile)) {
            p->position.y = (topTile + 1) * TILE_SIZE;
            p->velocity.y = 0; // Bonk head
        }
    }
}

// --- Main Player Logic ---

Player SpawnPlayer(float x, float y) {
    Player player = { 0 };
    player.position = (Vector2){ x, y };
    player.velocity = (Vector2){ 0, 0 };
    player.width = 16;
    player.height = 16;
    player.onGround = false;
    player.facing = 1;
    return player;
}

void UpdatePlayer(Player* player, Level* level) {
    bool left = IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT);
    bool right = IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT);
    bool run = IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_RIGHT_SHIFT);
    bool jumpHeld = IsKeyDown(KEY_SPACE);

    float accel = run ? RUN_ACCEL : WALK_ACCEL;
    float maxSpeed = run ? MAX_RUN_SPEED : MAX_WALK_SPEED;

    // 1. Horizontal Velocity
    if (left && !right) {
        player->facing = -1;
        if (player->velocity.x > 0) player->velocity.x -= SKID_DECEL;
        else if (player->velocity.x > -maxSpeed) player->velocity.x -= accel;
    } 
    else if (right && !left) {
        player->facing = 1;
        if (player->velocity.x < 0) player->velocity.x += SKID_DECEL;
        else if (player->velocity.x < maxSpeed) player->velocity.x += accel;
    } 
    else {
        if (player->velocity.x > FRICTION) player->velocity.x -= FRICTION;
        else if (player->velocity.x < -FRICTION) player->velocity.x += FRICTION;
        else player->velocity.x = 0;
    }

    // 2. Vertical Velocity (Gravity)
    if (player->onGround) {
        if (IsKeyPressed(KEY_SPACE)) {
            player->velocity.y = JUMP_SPEED;
            player->onGround = false;
        }
    } else {
        float currentGravity = (player->velocity.y > 0 || !jumpHeld) ? FALL_GRAVITY : GRAVITY;
        player->velocity.y += currentGravity;
        if (player->velocity.y > MAX_FALL_SPEED) player->velocity.y = MAX_FALL_SPEED;
    }

    // 3. Move and Resolve
    player->position.x += player->velocity.x;
    HandleHorizontalCollision(player, level);

    player->position.y += player->velocity.y;
    HandleVerticalCollision(player, level);
}

void DrawPlayerAt(Player* player, Vector2 pos) {
    static Tileset marioTileset;
    static Texture2D playerTextures[TOTAL_PLAYER_FRAMES];
    static bool loaded = false;

    if (!loaded) {
        marioTileset = LoadTileset("assets/mario_tileset.png");
        playerTextures[FRAME_IDLE]   = GetTileTexture(&marioTileset, FRAME_IDLE);
        playerTextures[FRAME_CROUCH] = GetTileTexture(&marioTileset, FRAME_CROUCH);
        playerTextures[FRAME_WALK_1] = GetTileTexture(&marioTileset, FRAME_WALK_1);
        playerTextures[FRAME_WALK_2] = GetTileTexture(&marioTileset, FRAME_WALK_2);
        playerTextures[FRAME_WALK_3] = GetTileTexture(&marioTileset, FRAME_WALK_3);
        playerTextures[FRAME_JUMP]   = GetTileTexture(&marioTileset, FRAME_JUMP);
        loaded = true;
    }

    // Animation Selection
    int frameIdx = FRAME_IDLE;
    float absSpeed = fabs(player->velocity.x);
    static float animTimer = 0.0f;
    static int animFrame = FRAME_WALK_1;

    if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN)) {
        frameIdx = FRAME_CROUCH;
    } 
    else if (!player->onGround) {
        frameIdx = FRAME_JUMP;
    } 
    else if (absSpeed > 0.1f) {
        animTimer += (absSpeed > MAX_WALK_SPEED) ? ANIM_RUN_SPEED : ANIM_WALK_SPEED;
        if (animTimer >= 1.0f) {
            animTimer = 0.0f;
            animFrame++;
            if (animFrame > FRAME_WALK_3) animFrame = FRAME_WALK_1;
        }
        frameIdx = animFrame;
    } 
    else {
        frameIdx = FRAME_IDLE;
        animTimer = 0.0f;
        animFrame = FRAME_WALK_1;
    }

    Texture2D tex = playerTextures[frameIdx];
    
    // Flip based on facing direction
    Rectangle sourceRec = { 0, 0, (float)tex.width * player->facing, (float)tex.height };
    
    // Draw from feet up
    Rectangle destRec = { 
        pos.x, 
        pos.y + (player->height - tex.height), 
        (float)player->width, 
        (float)tex.height 
    };

    DrawTexturePro(tex, sourceRec, destRec, (Vector2){0, 0}, 0.0f, WHITE);
}