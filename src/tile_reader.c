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

    ts.texture = LoadTextureFromImage(img);
    // Add this line here:
    SetTextureFilter(ts.texture, TEXTURE_FILTER_POINT);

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
// Returns a Texture2D containing just one tile
Texture2D GetTileTexture(Tileset* ts, int tileIndex) {
    if (tileIndex < 0 || tileIndex >= ts->count) return (Texture2D){0};
    
    // 1. Get the rectangle for this tile
    Rectangle rec = ts->tileRecs[tileIndex];
    
    // 2. Turn the GPU texture back into an Image (CPU RAM)
    Image fullImg = LoadImageFromTexture(ts->texture);
    
    // 3. Crop just the tile we want
    Image tileImg = ImageFromImage(fullImg, rec); 
    
    // 4. Turn that small image into its own GPU texture
    Texture2D tileTex = LoadTextureFromImage(tileImg);
    
    // 5. Clean up CPU memory
    UnloadImage(tileImg);
    UnloadImage(fullImg);
    
    return tileTex;
}