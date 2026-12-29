#pragma once
#include "assets.h"
#include "ground.h"

// Trees, rocks, cars and the office building.
struct Prop {
    const char* art;
    Vector2 position;   // bottom center
    float width;        // how wide and deep the solid part is, 0 = walk through
    float depth;
};

const int PROP_CELL = 300;

// The office picture is lined up so the middle of its door is at officeDoor.
const Vector2 OFFICE_DOOR_IN_ART = { 143, 462 };

inline Rectangle OfficeSolid(const Game& g) {
    return { g.officeDoor.x - 238, g.officeDoor.y - 220, 548, 220 };
}

inline std::vector<Prop> PropsNear(const Game& g, Vector2 center) {
    std::vector<Prop> props;
    int cx = (int)floorf(center.x / PROP_CELL), cy = (int)floorf(center.y / PROP_CELL);
    for (int y = cy - 4; y <= cy + 4; y++) {
        for (int x = cx - 5; x <= cx + 5; x++) {
            unsigned int luck = Hash(x, y, g.seed + 50);
            if (luck % 100 >= 72) continue;
            Vector2 spot = { x * (float)PROP_CELL + 40 + (luck >> 8) % 220, y * (float)PROP_CELL + 40 + (luck >> 16) % 220 };
            if (fabsf(spot.x) < 170 && fabsf(spot.y) < 170) continue;
            if (fabsf(spot.x - g.officeDoor.x) < 760 && spot.y > g.officeDoor.y - 420 && spot.y < g.officeDoor.y + 620) continue;

            int kind = (luck >> 4) % 100;
            if (kind < 34)      props.push_back({ "outside/tree", spot, 30, 20 });
            else if (kind < 50) props.push_back({ "outside/tree2", spot, 30, 20 });
            else if (kind < 62) props.push_back({ "outside/deadtree", spot, 24, 18 });
            else if (kind < 78) props.push_back({ "outside/bush", spot, 0, 0 });
            else if (kind < 90) props.push_back({ "outside/rock", spot, 44, 22 });
            else if (kind < 93) props.push_back({ "outside/car", spot, 124, 44 });
            else if (kind < 96) props.push_back({ "outside/car2", spot, 124, 44 });
            else                props.push_back({ "outside/barrel", spot, 34, 20 });
        }
    }

    // always the same things around the office
    Vector2 d = g.officeDoor;
    if (fabsf(center.x - d.x) < 2000 && fabsf(center.y - d.y) < 2000) {
        props.push_back({ "outside/lamp", { d.x - 150, d.y + 70 }, 14, 12 });
        props.push_back({ "outside/lamp", { d.x + 150, d.y + 70 }, 14, 12 });
        props.push_back({ "outside/car", { d.x - 330, d.y + 170 }, 124, 44 });
        props.push_back({ "outside/car2", { d.x + 340, d.y + 210 }, 124, 44 });
        props.push_back({ "outside/barrel", { d.x + 205, d.y + 60 }, 34, 20 });
        props.push_back({ "outside/barrel", { d.x + 240, d.y + 76 }, 34, 20 });
        props.push_back({ "outside/bush", { d.x - 210, d.y + 50 }, 0, 0 });
        props.push_back({ "outside/tree2", { d.x - 420, d.y + 20 }, 30, 20 });
    }
    return props;
}

inline void FindOutsideSolids(Game& g) {
    g.solids.clear();
    for (const Prop& prop : PropsNear(g, g.player)) {
        if (prop.width > 0) g.solids.push_back({ prop.position.x - prop.width / 2, prop.position.y - prop.depth, prop.width, prop.depth });
    }
    g.solids.push_back(OfficeSolid(g));
}

inline void DrawOffice(const Game& g) {
    // see through the building while the player is behind it
    Rectangle solid = OfficeSolid(g);
    bool behind = g.player.x > solid.x - 30 && g.player.x < solid.x + solid.width + 30 &&
                  g.player.y < solid.y + 20 && g.player.y > g.officeDoor.y - 1000;
    Vector2 corner = { floorf(g.officeDoor.x - OFFICE_DOOR_IN_ART.x * ART_SCALE), floorf(g.officeDoor.y - OFFICE_DOOR_IN_ART.y * ART_SCALE) };
    DrawTextureEx(Art("outside/office"), corner, 0.0f, ART_SCALE, Fade(WHITE, behind ? 0.45f : 1.0f));
}

inline bool AtOfficeDoor(const Game& g) {
    return fabsf(g.player.x - g.officeDoor.x) < 40 && g.player.y > g.officeDoor.y && g.player.y < g.officeDoor.y + 24;
}

// The see-through arrow that shows the way to the office.
inline void DrawOfficeArrow(const Game& g) {
    float dx = g.officeDoor.x - g.player.x, dy = g.officeDoor.y - g.player.y;
    float distance = sqrtf(dx * dx + dy * dy);
    if (distance < 420) return;
    float angle = atan2f(dy, dx);
    float bounce = sinf(g.gameTime * 4) * 6;
    Vector2 center = GetWorldToScreen2D({ g.player.x, g.player.y - BODY_HEIGHT }, g.camera);
    Vector2 spot = { center.x + cosf(angle) * (150 + bounce), center.y + sinf(angle) * (150 + bounce) };
    Texture2D& art = Art("outside/arrow");
    float w = art.width * ART_SCALE, h = art.height * ART_SCALE;
    DrawTexturePro(art, { 0, 0, (float)art.width, (float)art.height }, { spot.x, spot.y, w, h }, { w / 2, h / 2 }, angle * RAD2DEG, Fade(WHITE, 0.5f));
    const char* label = TextFormat("%d m", (int)(distance / 40));
    DrawText(label, spot.x - MeasureText(label, 20) / 2, spot.y + 40, 20, Fade(BLACK, 0.55f));
}
