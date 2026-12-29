#pragma once
#include "types.h"
#include <cmath>
#include <functional>
#include <map>

inline std::map<std::string, Texture2D> loadedArt;
inline Texture2D playerSprites[4][3];
inline Sound gunSound;

// Gets a picture from the art folder. It is only loaded the first time.
inline Texture2D& Art(const std::string& name) {
    auto found = loadedArt.find(name);
    if (found == loadedArt.end()) {
        Texture2D texture = LoadTexture(("art/" + name + ".png").c_str());
        found = loadedArt.insert({ name, texture }).first;
    }
    return found->second;
}

inline void LoadAssets() {
    // 0 = down, 1 = up, 2 = left, 3 = right
    const char* files[4][3] = {
        { "looking at us standing still", "looking at us walking", "looking at us walking2" },
        { "looking away standing still", "looking away walking", "looking away walking2" },
        { "looking left standing", "looking left walking", "looking left standing" },
        { "looking right standing", "looking right walking", "looking right standing" }
    };
    for (int way = 0; way < 4; way++)
        for (int step = 0; step < 3; step++)
            playerSprites[way][step] = LoadTexture(TextFormat("player/%s.png", files[way][step]));
    gunSound = LoadSound("driken5482-retro-laser-1-236669.mp3");
}

inline void UnloadAssets() {
    for (auto& art : loadedArt) UnloadTexture(art.second);
    loadedArt.clear();
    for (auto& way : playerSprites)
        for (auto& sprite : way) UnloadTexture(sprite);
    UnloadSound(gunSound);
}

// Draws art so its bottom center is at (x, y).
inline void DrawArt(const std::string& name, float x, float y, Color tint = WHITE) {
    Texture2D& art = Art(name);
    float w = art.width * ART_SCALE, h = art.height * ART_SCALE;
    DrawTextureEx(art, { floorf(x - w / 2), floorf(y - h) }, 0.0f, ART_SCALE, tint);
}
