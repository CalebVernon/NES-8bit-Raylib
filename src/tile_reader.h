#pragma once
#include "raylib.h"

#define TILE_SIZE 16
#define MAX_TILES 1024

typedef struct {
    Texture2D texture;      // Entire tileset texture
    Rectangle tileRecs[MAX_TILES]; // Rectangles for each tile
    int count;
} Tileset;

// Load tileset from image file
Tileset LoadTileset(const char* filename);

// Draw a tile at screen position using tile index
void DrawTile(Tileset* ts, int tileIndex, Vector2 pos);

// Free tileset memory
void UnloadTileset(Tileset* ts);

Texture2D GetTileTexture(Tileset* ts, int tileIndex);