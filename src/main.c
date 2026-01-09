#include "raylib.h"
#include "tile_reader.h"
#include "level_builder.h"
#include "player.h"

#define NES_WIDTH 256
#define NES_HEIGHT 240
#define SCALE 3   // how much bigger the window should be

int main(void)
{
    // Initialize window
    InitWindow(NES_WIDTH * SCALE, NES_HEIGHT * SCALE, "NES Engine Starter");

    // NES-resolution render target
    RenderTexture2D target = LoadRenderTexture(NES_WIDTH, NES_HEIGHT);

    // Create player
    Player player = SpawnPlayer(100, 50);

    // Load tileset (256x256 image, 16x16 tiles)
    Tileset tileset = LoadTileset("assets/tileset.png");

    // Create level (ground on bottom rows)
    Level level = CreateBasicLevel();

    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        // -------- UPDATE --------
        UpdatePlayer(&player, &level);

        // -------- DRAW TO NES TEXTURE --------
        BeginTextureMode(target);
        ClearBackground(BLACK);

        DrawLevel(&level, &tileset, 1);
        DrawPlayer(&player);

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

    UnloadTileset(&tileset);
    UnloadRenderTexture(target);
    CloseWindow();

    return 0;
}
