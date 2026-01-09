#include "tile_reader.h"

// Keyed colors to be transparent (pink tones)
static bool IsTransparent(Color c) {
    unsigned int hex = (c.r << 16) | (c.g << 8) | c.b;
    return hex == 0xD800FF || hex == 0xFF00FF;
}

Tileset LoadTileset(const char* filename) {
    Tileset ts = {0};

    // Load image
    Image img = LoadImage(filename);
    ImageFormat(&img, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);

    // Make keyed colors transparent across entire image
    for (int y = 0; y < img.height; y++) {
        for (int x = 0; x < img.width; x++) {
            Color c = GetImageColor(img, x, y);
            if (IsTransparent(c)) {
                c.a = 0;
                ImageDrawPixel(&img, x, y, c);
            }
        }
    }

    // Upload to GPU once
    ts.texture = LoadTextureFromImage(img);

    // Calculate tile rectangles
    ts.count = 0;
    for (int y = 0; y < img.height; y += TILE_SIZE) {
        for (int x = 0; x < img.width; x += TILE_SIZE) {
            if (ts.count >= MAX_TILES) break;
            ts.tileRecs[ts.count] = (Rectangle){ (float)x, (float)y, TILE_SIZE, TILE_SIZE };
            ts.count++;
        }
    }

    UnloadImage(img);
    return ts;
}

void DrawTile(Tileset* ts, int tileIndex, Vector2 pos) {
    if (tileIndex < 0 || tileIndex >= ts->count) return;
    DrawTextureRec(ts->texture, ts->tileRecs[tileIndex], pos, WHITE);
}

void UnloadTileset(Tileset* ts) {
    UnloadTexture(ts->texture);
    ts->count = 0;
}
