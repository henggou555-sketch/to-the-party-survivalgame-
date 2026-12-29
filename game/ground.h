#pragma once
#include "types.h"
#include <algorithm>
#include <cmath>
#include <map>

// The ground is made of 24 pixel tiles (they used to be 100). Tiles are painted
// in chunks, and each chunk is only painted once, when you first get near it.
const int TILE = 24;
const int TILE_ART = 12;            // a tile is 12x12 art pixels
const int CHUNK_TILES = 16;
const int CHUNK = TILE * CHUNK_TILES;

enum GroundType { GRASS, DIRT, PAVEMENT };

struct Ground {
    unsigned int seed = 0;
    float dirtLevel = 0.0f;
    std::map<std::pair<int, int>, Texture2D> chunks;
};
inline Ground ground;

// Scrambles a position into a random looking number that never changes.
inline unsigned int Hash(int x, int y, unsigned int seed) {
    unsigned int h = seed + (unsigned int)x * 374761393u + (unsigned int)y * 668265263u;
    h = (h ^ (h >> 13)) * 1274126177u;
    h = (h ^ (h >> 15)) * 2246822519u;
    return h ^ (h >> 16);
}

inline float SmoothNoise(float x, float y, unsigned int seed) {
    int x0 = (int)floorf(x), y0 = (int)floorf(y);
    float fx = x - x0, fy = y - y0;
    fx = fx * fx * (3 - 2 * fx);
    fy = fy * fy * (3 - 2 * fy);
    auto value = [&](int a, int b) { return (Hash(a, b, seed) & 0xffff) / 65535.0f; };
    float top = value(x0, y0) + (value(x0 + 1, y0) - value(x0, y0)) * fx;
    float low = value(x0, y0 + 1) + (value(x0 + 1, y0 + 1) - value(x0, y0 + 1)) * fx;
    return top + (low - top) * fy;
}

inline float DirtNoise(int tx, int ty) {
    return SmoothNoise(tx / 7.0f, ty / 7.0f, ground.seed) * 0.75f + SmoothNoise(tx / 2.5f, ty / 2.5f, ground.seed + 99) * 0.25f;
}

inline GroundType TileAt(const Game& g, int tx, int ty) {
    // cracked pavement in front of the office
    float dx = tx * TILE - g.officeDoor.x - 30, dy = ty * TILE - g.officeDoor.y - 10;
    float ragged = SmoothNoise(tx / 3.0f, ty / 3.0f, ground.seed + 7) * 150;
    if (fabsf(dx) < 420 + ragged && dy > -330 - ragged && dy < 260 + ragged) {
        return DirtNoise(tx, ty) < ground.dirtLevel * 0.8f ? GRASS : PAVEMENT;
    }
    return DirtNoise(tx, ty) < ground.dirtLevel ? DIRT : GRASS;
}

inline void ResetGround(unsigned int seed) {
    for (auto& chunk : ground.chunks) UnloadTexture(chunk.second);
    ground.chunks.clear();
    ground.seed = seed;

    // find the level that makes exactly 1/4 of the world dirt and 3/4 grass
    std::vector<float> samples;
    for (int i = 0; i < 10000; i++) samples.push_back(DirtNoise((i % 100) * 5, (i / 100) * 5));
    std::sort(samples.begin(), samples.end());
    ground.dirtLevel = samples[samples.size() / 4];
}

inline Texture2D PaintChunk(const Game& g, int cx, int cy) {
    const int size = CHUNK_TILES * TILE_ART;
    const Color grass[] = { { 92, 158, 72, 255 }, { 84, 148, 66, 255 }, { 101, 168, 78, 255 }, { 76, 137, 61, 255 } };
    const Color dirt[] = { { 150, 108, 72, 255 }, { 141, 100, 66, 255 }, { 160, 118, 80, 255 }, { 128, 89, 59, 255 } };
    const Color stone[] = { { 128, 132, 142, 255 }, { 121, 125, 135, 255 }, { 136, 140, 150, 255 }, { 104, 108, 119, 255 } };

    // look up the tiles in this chunk, plus one tile around the outside
    std::vector<GroundType> tiles((CHUNK_TILES + 2) * (CHUNK_TILES + 2));
    for (int ty = 0; ty < CHUNK_TILES + 2; ty++)
        for (int tx = 0; tx < CHUNK_TILES + 2; tx++)
            tiles[ty * (CHUNK_TILES + 2) + tx] = TileAt(g, cx * CHUNK_TILES + tx - 1, cy * CHUNK_TILES + ty - 1);

    // nudging each lookup a little makes the edges between tiles ragged
    auto typeAt = [&](int x, int y) {
        int wx = cx * size + x, wy = cy * size + y;
        int nx = x + (int)(SmoothNoise(wx / 3.0f, wy / 3.0f, ground.seed + 3) * 9) - 4;
        int ny = y + (int)(SmoothNoise(wx / 3.0f, wy / 3.0f, ground.seed + 4) * 9) - 4;
        int tx = std::clamp((nx + TILE_ART) / TILE_ART, 0, CHUNK_TILES + 1);
        int ty = std::clamp((ny + TILE_ART) / TILE_ART, 0, CHUNK_TILES + 1);
        return tiles[ty * (CHUNK_TILES + 2) + tx];
    };

    Image image = GenImageColor(size, size, grass[0]);
    Color* pixels = (Color*)image.data;
    for (int y = 0; y < size; y++) {
        for (int x = 0; x < size; x++) {
            int wx = cx * size + x, wy = cy * size + y;
            GroundType type = typeAt(x, y);
            const Color* colors = type == GRASS ? grass : type == DIRT ? dirt : stone;
            float patch = SmoothNoise(wx / 9.0f, wy / 9.0f, ground.seed + 5);
            unsigned int luck = Hash(wx, wy, ground.seed + 6) % 100;
            Color color = colors[patch < 0.35f ? 1 : patch > 0.7f ? 2 : 0];
            if (luck < 7) color = colors[3];
            else if (luck < 13) color = colors[2];
            if (type == PAVEMENT && ((wx % 24 + 24) % 24 == 0 || (wy % 24 + 24) % 24 == 0)) color = { 92, 95, 106, 255 };
            if (type != GRASS && typeAt(x, y - 2) == GRASS) color = type == DIRT ? Color{ 104, 70, 48, 255 } : Color{ 84, 88, 98, 255 };
            if (type == GRASS && typeAt(x, y + 1) != GRASS) color = { 62, 116, 52, 255 };
            pixels[y * size + x] = color;
        }
    }

    // small details: grass blades, flowers and pebbles
    for (int ty = 0; ty < CHUNK_TILES; ty++) {
        for (int tx = 0; tx < CHUNK_TILES; tx++) {
            unsigned int luck = Hash(cx * CHUNK_TILES + tx, cy * CHUNK_TILES + ty, ground.seed + 8);
            int x = tx * TILE_ART + 2 + (luck >> 8) % 7, y = ty * TILE_ART + 3 + (luck >> 12) % 6;
            GroundType type = typeAt(x, y);
            if (type == GRASS && luck % 100 < 22) {
                Color blade = { 58, 112, 50, 255 };
                ImageDrawRectangle(&image, x, y, 1, 3, blade);
                ImageDrawRectangle(&image, x + 2, y - 1, 1, 4, { 122, 186, 92, 255 });
                ImageDrawRectangle(&image, x + 4, y, 1, 3, blade);
            }
            else if (type == GRASS && luck % 100 < 26) {
                Color petals[] = { { 240, 236, 220, 255 }, { 242, 200, 80, 255 }, { 210, 110, 150, 255 } };
                Color petal = petals[(luck >> 16) % 3];
                ImageDrawRectangle(&image, x, y + 1, 3, 1, petal);
                ImageDrawRectangle(&image, x + 1, y, 1, 3, petal);
                ImageDrawPixel(&image, x + 1, y + 1, { 190, 130, 40, 255 });
            }
            else if (type != GRASS && luck % 100 < 18) {
                ImageDrawRectangle(&image, x, y, 3, 2, { 170, 164, 156, 255 });
                ImageDrawRectangle(&image, x, y + 2, 3, 1, { 92, 72, 58, 255 });
            }
        }
    }

    Texture2D texture = LoadTextureFromImage(image);
    UnloadImage(image);
    return texture;
}

inline void DrawGround(const Game& g) {
    float left = g.camera.target.x - SCREEN_W / 2.0f, top = g.camera.target.y - SCREEN_H / 2.0f;
    int firstX = (int)floorf(left / CHUNK), lastX = (int)floorf((left + SCREEN_W) / CHUNK);
    int firstY = (int)floorf(top / CHUNK), lastY = (int)floorf((top + SCREEN_H) / CHUNK);

    // forget chunks that are far away
    for (auto it = ground.chunks.begin(); it != ground.chunks.end();) {
        if (it->first.first < firstX - 3 || it->first.first > lastX + 3 || it->first.second < firstY - 3 || it->first.second > lastY + 3) {
            UnloadTexture(it->second);
            it = ground.chunks.erase(it);
        }
        else { ++it; }
    }

    for (int cy = firstY; cy <= lastY; cy++) {
        for (int cx = firstX; cx <= lastX; cx++) {
            auto found = ground.chunks.find({ cx, cy });
            if (found == ground.chunks.end()) found = ground.chunks.insert({ { cx, cy }, PaintChunk(g, cx, cy) }).first;
            DrawTextureEx(found->second, { (float)cx * CHUNK, (float)cy * CHUNK }, 0.0f, ART_SCALE, WHITE);
        }
    }
}
