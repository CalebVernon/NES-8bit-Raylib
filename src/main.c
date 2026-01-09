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

    // RenderTexture for NES resolution
    RenderTexture2D target = LoadRenderTexture(NES_WIDTH, NES_HEIGHT);

    Player player = SpawnPlayer(100, 100);

    // Load tileset (256x256 image, 16x16 tiles)
    Tileset tileset = LoadTileset("assets/tileset.png");

    // Create the simple level (bottom 2 rows filled with tile index 0)
    Level level = CreateBasicLevel();

    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        // --- Draw to RenderTexture ---
        BeginTextureMode(target);
        ClearBackground(BLACK); // NES background

        // Draw the level scaled up
        DrawLevel(&level, &tileset, 1); // 1 = NES scale, final scaling done on window
        DrawPlayer(&player);
        UpdatePlayer(&player);
        
        EndTextureMode();

        // --- Draw scaled RenderTexture to window ---
        BeginDrawing();
        ClearBackground(BLACK);

        DrawTexturePro(
            target.texture,
            (Rectangle){0, 0, NES_WIDTH, -NES_HEIGHT}, 
            (Rectangle){0, 0, NES_WIDTH*SCALE, NES_HEIGHT*SCALE},
            (Vector2){0, 0},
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
