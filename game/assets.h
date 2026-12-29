#pragma once
#include "types.h"
#include <cmath>
#include <functional>
#include <map>

inline std::map<std::string, Texture2D> loadedArt;
inline Texture2D playerSprites[4][3];
inline Sound gunSound;
inline std::map<std::string, Sound> loadedSounds;

inline Sound& GetSound(const std::string& name) {
    auto found = loadedSounds.find(name);
    if (found == loadedSounds.end()) found = loadedSounds.insert({ name, LoadSound(("sounds/" + name + ".wav").c_str()) }).first;
    return found->second;
}

// Plays a sound from the sounds folder. Playing it again restarts it, so it never overlaps itself.
inline void Play(const std::string& name) { PlaySound(GetSound(name)); }

// Fast guns restart the sound at most 10 times a second so it does not turn into static.
inline void PlayGunSound() {
    static double lastTime = -1;
    if (GetTime() - lastTime < 0.1) return;
    lastTime = GetTime();
    PlaySound(gunSound);
}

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
    for (auto& sound : loadedSounds) UnloadSound(sound.second);
    loadedSounds.clear();
}

// Draws art so its bottom center is at (x, y).
inline void DrawArt(const std::string& name, float x, float y, Color tint = WHITE) {
    Texture2D& art = Art(name);
    float w = art.width * ART_SCALE, h = art.height * ART_SCALE;
    DrawTextureEx(art, { floorf(x - w / 2), floorf(y - h) }, 0.0f, ART_SCALE, tint);
}
