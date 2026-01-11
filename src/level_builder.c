#include "level_builder.h"

// Fill bottom 2 rows with tile 0, rest empty
Level CreateBasicLevel() {
    Level level;

    // Initialize all tiles to -1 (empty)
    for (int y = 0; y < LEVEL_HEIGHT; y++) {
        for (int x = 0; x < LEVEL_WIDTH; x++) {
            level.tiles[y][x] = -1; // -1 = empty
        }
    }

    // Explicitly fill bottom two rowss
    int bottomRow1 = LEVEL_HEIGHT - 4; // second-to-last row
    int bottomRow2 = LEVEL_HEIGHT - 3; // last row

    for (int x = 0; x < LEVEL_WIDTH; x++) {
        level.tiles[bottomRow1][x] = 0;
        level.tiles[bottomRow2][x] = 0;
    }

    return level;
}

// Draw level using tileset
void DrawLevel(Level* level, Tileset* tileset, int scale) {
    for (int y = 0; y < LEVEL_HEIGHT; y++) {
        for (int x = 0; x < LEVEL_WIDTH; x++) {
            int tileIndex = level->tiles[y][x];
            if (tileIndex >= 0 && tileIndex < tileset->count) {
                Rectangle src = tileset->tileRecs[tileIndex];
                Vector2 pos = { x * TILE_SIZE * scale, y * TILE_SIZE * scale };
                DrawTextureRec(tileset->texture, src, pos, WHITE);
            }
        }
    }
}
