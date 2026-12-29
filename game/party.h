#pragma once
#include "puzzles.h"

// The top floor. Walk up to the cake and you win.
struct FamilyMember { const char* art; float x, y; const char* hello; };
const FamilyMember FAMILY[] = {
    { "mom",      10.4f, 8.6f,  "You made it!" },
    { "dad",      15.6f, 8.6f,  "That's my kid!" },
    { "grandma",  17.6f, 7.2f,  "You look so thin. Eat!" },
    { "grandpa",  8.3f, 7.2f,   "Did you like my jukebox?" },
    { "aunt",     19.4f, 9.4f,  "I saved you some cake" },
    { "uncle",    6.4f, 9.4f,   "Did the wires zap you too?" },
    { "sister",   9, 11,        "What took you so long?" },
    { "brother",  17, 11,       "Can I see your gun?" }
};
const float PARTY_SECONDS = 6.0f;

inline void UpdateParty(Game& g, float dt) {
    if (!IsSoundPlaying(GetSound("party"))) Play("party");
    if (g.partyTimer > 0) {
        g.partyTimer += dt;
        if (g.partyTimer > PARTY_SECONDS) g.won = true;
    }
    else if (Distance(g.player, { 13 * GRID, 7.4f * GRID }) < 190) {
        g.partyTimer = 0.01f;
        Say(g, "SURPRISE!!!", PARTY_SECONDS);
    }
}

inline void DrawSpeech(const char* text, float x, float y) {
    float width = MeasureText(text, 18) + 24;
    Rectangle bubble = { x - width / 2, y - 34, width, 34 };
    DrawTriangle({ x - 8, y - 2 }, { x, y + 10 }, { x + 8, y - 2 }, WHITE);
    DrawRectangleRounded(bubble, 0.4f, 5, WHITE);
    DrawText(text, x - width / 2 + 12, y - 26, 18, { 50, 44, 60, 255 });
}

inline void DrawFamily(const Game& g, Layers& layers) {
    for (int i = 0; i < 8; i++) {
        const FamilyMember& person = FAMILY[i];
        float x = person.x * GRID, y = person.y * GRID;
        float hop = g.partyTimer > 0 ? fabsf(sinf(g.gameTime * 6 + i)) * 14 : 0;    // everyone jumps when you arrive
        layers.push_back({ y, [person, x, y, hop] {
            DrawShadow({ x, y }, 24);
            DrawArt(std::string("family/") + person.art, x, y + 20 - hop);
        } });
        if (Distance(g.player, { x, y }) < 130 || (g.partyTimer > 0 && ((int)(g.partyTimer / 1.5f) + i) % 4 == 0)) {
            layers.push_back({ 100000.0f + i, [person, x, y] { DrawSpeech(person.hello, x, y - 80); } });
        }
    }
}

inline void DrawConfetti(const Game& g) {
    const Color colors[] = { { 226, 72, 61, 255 }, { 242, 193, 78, 255 }, { 79, 176, 198, 255 }, { 139, 195, 74, 255 }, { 176, 90, 208, 255 } };
    for (int i = 0; i < 160; i++) {
        unsigned int luck = Hash(i, 0, 77);
        float fall = 120 + luck % 160;
        float y = fmodf((luck >> 8) % SCREEN_H + g.partyTimer * fall, SCREEN_H + 40.0f) - 20;
        float x = (luck >> 4) % SCREEN_W + sinf(g.partyTimer * 3 + i) * 18;
        DrawRectangle(x, y, 8, 8, colors[i % 5]);
    }
}
