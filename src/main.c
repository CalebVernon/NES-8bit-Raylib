#include "raylib.h"
#include "tile_reader.h"
#include "level_builder.h"
#include "player.h"

#define NES_WIDTH 256
#define NES_HEIGHT 224
#define SCALE 3   // window scale

int main(void)
{
    // ----- INIT -----
    InitWindow(NES_WIDTH * SCALE, NES_HEIGHT * SCALE, "NES Engine Starter");

    // NES-resolution render target
    RenderTexture2D target = LoadRenderTexture(NES_WIDTH, NES_HEIGHT);

    // Player
    Player player = SpawnPlayer(100, 50);

    // Tileset (16x16 tiles)
    Tileset tileset = LoadTileset("assets/tileset.png");

    // Level (ground on bottom rows)
    Level level = CreateBasicLevel();

    SetTargetFPS(60);

    // Camera X (forward-only)
    float cameraX = 0.0f;

    // -------- GAME LOOP --------
    while (!WindowShouldClose())
    {
        // -------- UPDATE --------
        UpdatePlayer(&player, &level);

        // -------- CAMERA (forward-only) --------
        float centerX = NES_WIDTH / 2.0f;
        float desiredCameraX = player.position.x - centerX;

        if (desiredCameraX > cameraX) cameraX = desiredCameraX; // only scroll forward
        if (cameraX < 0) cameraX = 0;                           // clamp to 0

        // -------- DRAW TO NES TEXTURE --------
        BeginTextureMode(target);
        ClearBackground(BLACK);

        // Draw level with camera offset
        for (int y = 0; y < LEVEL_HEIGHT; y++) {
            for (int x = 0; x < LEVEL_WIDTH; x++) {
                int tileIndex = level.tiles[y][x];
                if (tileIndex >= 0 && tileIndex < tileset.count) {
                    Rectangle src = tileset.tileRecs[tileIndex];
                    Vector2 pos = {
                        x * TILE_SIZE - cameraX, // subtract cameraX for scrolling
                        y * TILE_SIZE
                    };
                    DrawTextureRec(tileset.texture, src, pos, WHITE);
                }
            }
        }

        // Draw player with camera offset
        Vector2 playerPos = { player.position.x - cameraX, player.position.y };
        DrawPlayerAt(&player, playerPos); // <-- new function that takes position

        EndTextureMode();

        // -------- DRAW TO WINDOW (SCALED) --------
        BeginDrawing();
        ClearBackground(BLACK);

        DrawTexturePro(
            target.texture,
            (Rectangle){ 0, 0, NES_WIDTH, -NES_HEIGHT }, // flip Y
            (Rectangle){ 0, 0, NES_WIDTH * SCALE, NES_HEIGHT * SCALE },
            (Vector2){ 0, 0 },
            0.0f,
            WHITE
        );

        EndDrawing();
    }

    // ----- CLEANUP -----
    UnloadTileset(&tileset);
    UnloadRenderTexture(target);
    CloseWindow();

    return 0;
}
