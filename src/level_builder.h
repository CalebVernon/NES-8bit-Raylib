#pragma once
#include "raylib.h"
#include "tile_reader.h"

#define LEVEL_WIDTH  16
#define LEVEL_HEIGHT 16

typedef struct {
    int tiles[LEVEL_HEIGHT][LEVEL_WIDTH];
} Level;

// Create a basic level (bottom 2 rows filled with tile 0)
Level CreateBasicLevel();

// Draw the level using a tileset
void DrawLevel(Level* level, Tileset* tileset, int scale);
