#pragma once
#include "combat.h"

// The inside of the office. Everything is placed on a grid of 48 pixel squares.
const float GRID = 48.0f;
const float WALL_HEIGHT = 112.0f;
const int TOP_FLOOR = 7;
const float STAIRS_DOWN_X = 4, STAIRS_UP_X = 30;    // where the stairs are on the back wall
const float FRONT_DOOR_X = 17;

struct Furniture {
    std::string art;
    float x, y;     // bottom center in grid squares. Below 0 means it hangs on the back wall.
};

struct FloorPlan {
    const char* name;
    const char* style;      // which wall and floor pictures to use
    float width, height;
    int zombies, zombieHealth;
    std::vector<Rectangle> walls;       // inner walls, in grid squares
    std::vector<Furniture> furniture;
};

// How deep the solid part of each piece is. Anything not listed can be walked over.
inline float SolidDepth(const std::string& art) {
    static const std::map<std::string, float> depths = {
        { "desk", 38 }, { "deskbroken", 38 }, { "desk2", 38 }, { "reception", 50 }, { "bookshelf", 28 }, { "bookshelf2", 28 },
        { "cabinet", 28 }, { "copier", 36 }, { "boxes", 40 }, { "cooler", 24 }, { "plant", 20 }, { "trash", 18 }, { "sofa", 44 },
        { "sofa2", 44 }, { "lowtable", 34 }, { "meeting", 72 }, { "fridge", 30 }, { "counter", 42 }, { "sink", 42 }, { "stove", 42 },
        { "island", 48 }, { "diner", 46 }, { "roundtable", 52 }, { "coffeebar", 52 }, { "vending", 34 }, { "stool", 14 },
        { "barshelf", 24 }, { "partytable", 72 }, { "gifts", 36 }, { "speaker", 28 }, { "bossdesk", 56 }, { "jukebox", 34 }
    };
    auto found = depths.find(art);
    return found == depths.end() ? 0 : found->second;
}

inline std::vector<FloorPlan> MakeFloorPlans() {
    std::vector<FloorPlan> plans(TOP_FLOOR + 1);

    plans[1] = { "Lobby", "lobby", 34, 20, 6, 2,
        { { 10, 0, 0.5f, 7 }, { 10, 12, 0.5f, 8 }, { 24, 0, 0.5f, 7 }, { 24, 12, 0.5f, 8 } },
        { { "rug", 17, 15 }, { "reception", 17, 8 }, { "chair", 17, 6.4f }, { "plant", 11.4f, 1.2f }, { "plant", 23.2f, 1.2f },
          { "windowbroken", 13, -0.9f }, { "whiteboard", 17, -0.9f }, { "window", 21, -0.9f }, { "clock", 7, -1.2f }, { "windowbroken", 8.7f, -0.9f },
          { "sofa", 4, 6 }, { "lowtable", 4, 8 }, { "sofa", 7.5f, 13.5f }, { "plant", 1, 5 }, { "vending", 1.2f, 11.5f }, { "cooler", 1, 14 },
          { "sofa", 4, 17.5f }, { "trash", 8.8f, 19.2f }, { "boxes", 1.5f, 19 }, { "desk", 27, 5 }, { "chair", 27, 5.9f }, { "deskbroken", 27, 10 }, { "chair", 28.2f, 10.8f },
          { "desk2", 31.5f, 10 }, { "chair", 31.5f, 10.9f }, { "cabinet", 25.6f, 1.2f }, { "cabinet", 26.8f, 1.2f }, { "bookshelf", 32.9f, 1.4f },
          { "desk", 27, 16 }, { "chair", 27, 16.9f }, { "deskbroken", 31.5f, 16 }, { "copier", 33, 19 }, { "plant", 25.2f, 19 },
          { "blood", 14, 11.6f }, { "papers", 20, 11 }, { "rubble", 13, 2 }, { "rubble", 29, 13 }, { "papers", 6, 10.6f }, { "blood", 30, 6 } } };

    plans[2] = { "Offices", "office", 34, 20, 8, 2,
        { { 0, 9.5f, 7, 0.5f }, { 11, 9.5f, 12, 0.5f }, { 27, 9.5f, 7, 0.5f }, { 17, 13, 0.5f, 7 } },
        { { "bookshelf", 8, 1.4f }, { "clock", 10.5f, -1.2f }, { "bookshelf2", 12, 1.4f }, { "window", 15, -0.9f }, { "windowbroken", 19.5f, -0.9f },
          { "painting", 23, -0.8f }, { "bookshelf", 25.5f, 1.4f }, { "cooler", 27.4f, 1.3f }, { "plant", 33, 1.4f }, { "trash", 1, 1 },
          { "desk", 8, 5 }, { "chair", 8, 5.9f }, { "desk", 12.5f, 5 }, { "chair", 12.5f, 5.9f }, { "deskbroken", 17, 5 }, { "chair", 18, 5.8f },
          { "desk2", 21.5f, 5 }, { "chair", 21.5f, 5.9f }, { "desk", 26, 5 }, { "chair", 26, 5.9f }, { "copier", 1.5f, 8.8f }, { "boxes", 32, 8.8f },
          { "meeting", 7, 15 }, { "chair", 5, 13 }, { "chair", 9, 13 }, { "cabinet", 1, 13 }, { "cabinet", 2.2f, 13 }, { "plant", 1, 19.2f }, { "trash", 15.8f, 19.4f },
          { "desk", 21, 14.5f }, { "chair", 21, 15.4f }, { "deskbroken", 26, 14.5f }, { "chair", 26, 15.4f }, { "desk2", 31, 14.5f }, { "chair", 31, 15.4f },
          { "desk", 21, 18.5f }, { "deskbroken", 26, 18.5f }, { "sofa", 31, 19 }, { "blood", 9, 8 }, { "papers", 14, 7.6f }, { "rubble", 19.5f, 2 }, { "blood", 24, 12.4f }, { "papers", 12, 17 } } };

    plans[3] = { "Kitchen", "kitchen", 34, 20, 9, 3,
        { { 21, 0, 0.5f, 8 }, { 21, 12.5f, 0.5f, 7.5f } },
        { { "fridge", 7.5f, 1.3f }, { "cupboard", 9.5f, -1.0f }, { "sink", 9.4f, 1.5f }, { "counter", 11.3f, 1.5f }, { "cupboard", 11.5f, -1.0f }, { "hood", 13.2f, -0.9f }, { "stove", 13.2f, 1.5f },
          { "counter", 15.1f, 1.5f }, { "window", 15.4f, -0.9f }, { "counter", 17, 1.5f }, { "fridge", 18.8f, 1.3f }, { "trash", 20.3f, 1.2f }, { "island", 9, 7 }, { "island", 14.5f, 7 },
          { "stove", 1.5f, 7 }, { "sink", 1.5f, 10 }, { "counter", 1.5f, 13 }, { "boxes", 1.6f, 19 }, { "boxes", 4, 19.2f }, { "cabinet", 19.8f, 18.8f }, { "clock", 18, -1.2f },
          { "diner", 9, 14 }, { "diner", 15.5f, 14 }, { "diner", 9, 18.5f }, { "diner", 15.5f, 18.5f }, { "vending", 23, 1.4f }, { "windowbroken", 25.5f, -0.9f }, { "plant", 33, 1.4f },
          { "diner", 26, 6 }, { "diner", 31, 9 }, { "diner", 26, 11.5f }, { "diner", 31, 15 }, { "diner", 25.5f, 17.5f }, { "trash", 22.4f, 19.2f }, { "plant", 33, 19.2f },
          { "blood", 11.5f, 4 }, { "blood", 5, 11 }, { "slime", 18, 10.5f }, { "rubble", 25.5f, 2 }, { "papers", 28.5f, 12.5f }, { "blood", 29, 18.5f } } };

    plans[4] = { "Cafe", "cafe", 34, 20, 10, 4,
        { { 7, 8.8f, 7, 0.5f }, { 25, 11, 0.5f, 9 } },
        { { "menu", 12, -0.9f }, { "coffeebar", 12, 4 }, { "barshelf", 16.8f, 1.2f }, { "clock", 9.3f, -1.2f }, { "painting", 20, -0.8f }, { "jukebox", 22.6f, 1.5f }, { "windowbroken", 24.5f, -0.9f },
          { "plant", 1, 1.5f }, { "plant", 27, 1.4f }, { "vending", 33, 1.5f }, { "stool", 10, 5 }, { "stool", 12, 5 }, { "stool", 14, 5 }, { "roundtable", 20, 6 }, { "roundtable", 28.5f, 7 },
          { "roundtable", 4, 11 }, { "roundtable", 10, 12.6f }, { "roundtable", 17, 12 }, { "roundtable", 22, 15 }, { "roundtable", 6, 17 }, { "roundtable", 14, 17.5f },
          { "sofa2", 29.5f, 14 }, { "lowtable", 29.5f, 16 }, { "sofa2", 29.5f, 19 }, { "bookshelf", 33, 12.5f }, { "trash", 1, 19.2f }, { "plant", 24, 19.2f }, { "boxes", 1.4f, 6 },
          { "slime", 6, 9.8f }, { "blood", 19, 9 }, { "papers", 25, 9.5f }, { "rubble", 24.5f, 2 }, { "blood", 11, 19 }, { "slime", 32, 17 } } };

    plans[5] = { "Records Room", "archive", 34, 20, 12, 5,
        { { 7, 9, 9, 0.5f }, { 20, 9, 8, 0.5f }, { 13, 13.5f, 0.5f, 6.5f }, { 23, 13.5f, 0.5f, 6.5f } },
        { { "bookshelf", 7, 1.4f }, { "bookshelf2", 9, 1.4f }, { "bookshelf", 11, 1.4f }, { "bookshelf", 13, 1.4f }, { "whiteboard", 16, -0.9f }, { "bookshelf2", 19, 1.4f }, { "bookshelf", 21, 1.4f },
          { "windowbroken", 23.5f, -0.9f }, { "cabinet", 25.6f, 1.2f }, { "copier", 33, 1.5f }, { "bookshelf", 8, 5.6f }, { "bookshelf2", 10, 5.6f }, { "bookshelf", 12, 5.6f },
          { "bookshelf", 21, 5.6f }, { "bookshelf2", 23, 5.6f }, { "bookshelf", 25, 5.6f }, { "sofa", 4, 13 }, { "lowtable", 4, 15 }, { "sofa", 4, 18.6f }, { "plant", 1, 11 }, { "boxes", 1.5f, 7 },
          { "meeting", 18.2f, 15 }, { "chair", 16.5f, 13 }, { "chair", 20, 13 }, { "cabinet", 14.6f, 19 }, { "cabinet", 15.8f, 19 }, { "trash", 21.8f, 19.2f },
          { "bookshelf", 26, 13.5f }, { "bookshelf2", 28, 13.5f }, { "bookshelf", 30, 13.5f }, { "bookshelf2", 26, 18 }, { "bookshelf", 28, 18 }, { "bookshelf", 30, 18 }, { "plant", 33, 19.2f },
          { "bookshelf", 9, 14 }, { "boxes", 10.5f, 19 }, { "papers", 16, 7 }, { "papers", 24, 8 }, { "blood", 6, 9.4f }, { "slime", 18, 11.6f }, { "papers", 10, 16.6f }, { "blood", 31, 10.8f } } };

    plans[6] = { "Boss Office", "boss", 34, 20, 6, 5, {},
        { { "rug2", 17, 13 }, { "bossdesk", 17, 5 }, { "chair", 17, 3.3f }, { "bookshelf", 8, 1.4f }, { "bookshelf", 25.6f, 1.4f }, { "window", 14, -0.9f }, { "windowbroken", 20, -0.9f },
          { "sofa2", 5, 9 }, { "lowtable", 5, 11 }, { "sofa2", 29, 9 }, { "lowtable", 29, 11 }, { "barshelf", 1.8f, 16 }, 
          { "cabinet", 33.2f, 13 }, { "cabinet", 33.2f, 15 }, { "speaker", 11, 1.2f }, { "speaker", 23, 1.2f },
          { "blood", 13, 9 }, { "blood", 21, 16 }, { "slime", 9, 15 }, { "papers", 20, 6.6f }, { "rubble", 20, 2 }, { "blood", 26, 5 } } };

    plans[7] = { "The Party", "party", 26, 16, 0, 0, {},
        { { "rug", 13, 13.5f }, { "banner", 13, -0.7f }, { "partytable", 13, 7 }, { "balloons", 8, 1.6f }, { "balloons", 18.2f, 1.6f }, { "balloons", 1, 9 }, { "balloons", 25, 9 },
          { "window", 21, -0.8f }, { "painting", 24, -0.7f }, { "gifts", 23, 14.8f }, { "gifts", 21, 15.4f }, { "speaker", 22.6f, 1.3f }, { "speaker", 6.6f, 1.3f }, { "roundtable", 4, 13 }, { "sofa", 21.5f, 11.5f },
          { "barshelf", 1.8f, 5.4f }, { "plant", 25.2f, 1.5f }, { "plant", 0.9f, 15.4f } } };
    return plans;
}

inline const FloorPlan& Plan(int floor) {
    static const std::vector<FloorPlan> plans = MakeFloorPlans();
    return plans[floor];
}

inline Texture2D& InsideArt(const std::string& name) { return Art("inside/" + name); }

// The boss puzzle is about counting things, so their number changes every game.
inline std::vector<Furniture> FurnitureOnFloor(const Game& g) {
    std::vector<Furniture> furniture = Plan(g.floor).furniture;
    if (g.floor == 6) {
        const Furniture extras[4][6] = {
            { { "plant", 1, 6.5f }, { "plant", 33, 6.5f }, { "plant", 12, 19.2f }, { "plant", 22, 19.2f }, { "plant", 33, 19.2f }, { "plant", 7, 19.2f } },
            { { "painting", 17.6f, -0.8f }, { "painting", 6.1f, -0.8f }, { "painting", 9.7f, -0.8f } },
            { { "clock", 12.2f, -1.2f }, { "clock", 22.2f, -1.2f }, { "clock", 27, -1.2f }, { "clock", 16.1f, -1.2f } },
            { { "stool", 3.8f, 15.4f }, { "stool", 3.8f, 16.8f }, { "stool", 5.4f, 16.1f }, { "stool", 2, 18 } }
        };
        for (int kind = 0; kind < 4; kind++)
            for (int i = 0; i < g.bossCounts[kind]; i++) furniture.push_back(extras[kind][i]);
    }
    return furniture;
}

inline void FindInsideSolids(Game& g) {
    const FloorPlan& plan = Plan(g.floor);
    float w = plan.width * GRID, h = plan.height * GRID;
    g.solids = { { -100, -200, w + 200, 200 }, { -100, h, w + 200, 200 }, { -100, -200, 100, h + 400 }, { w, -200, 100, h + 400 } };
    for (const Rectangle& wall : plan.walls) g.solids.push_back({ wall.x * GRID, wall.y * GRID, wall.width * GRID, wall.height * GRID });
    for (const Furniture& item : FurnitureOnFloor(g)) {
        float depth = SolidDepth(item.art);
        if (depth == 0) continue;
        float width = InsideArt(item.art).width * ART_SCALE - 6;
        g.solids.push_back({ item.x * GRID - width / 2, item.y * GRID - depth, width, depth });
    }
}

inline bool FloorIsClear(const Game& g) { return g.floorCleared[g.floor]; }

inline void SpawnFloorZombies(Game& g) {
    const FloorPlan& plan = Plan(g.floor);
    UpdatePathGrid(g, { 0, 0 }, (int)(plan.width * GRID / PathGrid::CELL), (int)(plan.height * GRID / PathGrid::CELL));
    for (int tries = 0; (int)g.zombies.size() < plan.zombies && tries < 3000; tries++) {
        Vector2 spot = { GetRandomValue(60, (int)(plan.width * GRID) - 60) * 1.0f, GetRandomValue(60, (int)(plan.height * GRID) - 60) * 1.0f };
        int cell = (int)(spot.y / PathGrid::CELL) * g.path.cols + (int)(spot.x / PathGrid::CELL);
        if (InsideSolid(g, spot, 22) || Distance(spot, g.player) < 450 || g.path.steps[cell] < 0) continue;
        bool spitter = GetRandomValue(1, 4) == 1;
        Zombie zombie = MakeZombie(spitter ? SPITTER : NORMAL, spot, plan.zombieHealth, spitter ? 100 : 120 + g.floor * 8);
        zombie.awake = false;
        zombie.facing = GetRandomValue(0, 3);
        g.zombies.push_back(zombie);
    }
    if (g.floor == 6) {
        Zombie boss = MakeZombie(BOSS, { 17 * GRID, 10 * GRID }, 150, 95);
        boss.awake = false;
        g.zombies.push_back(boss);
    }
}

// Puts the player on a floor. Floor 0 is outside.
inline void EnterFloor(Game& g, int floor, bool fromAbove) {
    bool cameOut = floor == 0 && g.floor > 0;
    g.floor = floor;
    if (floor != TOP_FLOOR) StopSound(GetSound("party"));
    g.bullets.clear();
    g.acid.clear();
    g.zombies.clear();
    g.droppedCoins.clear();
    g.path.timer = 0;
    if (floor == 0) {
        g.player = cameOut ? Vector2{ g.officeDoor.x, g.officeDoor.y + 60 } : Vector2{ 0, 0 };
        g.facing = 0;
        return;
    }
    if (fromAbove)       g.player = { STAIRS_UP_X * GRID, 70 };
    else if (floor == 1) g.player = { FRONT_DOOR_X * GRID, Plan(1).height * GRID - 70 };
    else                 g.player = { STAIRS_DOWN_X * GRID, 70 };
    g.facing = floor == 1 && !fromAbove ? 1 : 0;
    FindInsideSolids(g);
    if (!g.floorCleared[floor]) SpawnFloorZombies(g);
    Say(g, floor == TOP_FLOOR ? "You can hear music..." : TextFormat("Floor %d: %s", floor, Plan(floor).name), 4);
}

// Starts the slow fade to dark. The floor changes when it is fully dark.
inline void ChangeFloor(Game& g, int floor, bool fromAbove) {
    if (g.fade != NO_FADE) return;
    g.fade = FADE_OUT;
    Play("door");
    g.fadeTimer = 0;
    g.nextFloor = floor;
    g.nextFromAbove = fromAbove;
}

const float FADE_SECONDS = 0.9f;

inline void UpdateFade(Game& g, float dt) {
    g.fadeTimer += dt;
    if (g.fadeTimer < FADE_SECONDS) return;
    g.fadeTimer = 0;
    if (g.fade == FADE_OUT) {
        EnterFloor(g, g.nextFloor, g.nextFromAbove);
        g.fade = FADE_IN;
    }
    else {
        g.fade = NO_FADE;
    }
}

inline void UpdateFloor(Game& g, float dt) {
    const FloorPlan& plan = Plan(g.floor);
    if (!g.floorCleared[g.floor] && g.zombies.empty() && (g.solved[g.floor] || plan.zombies == 0)) {
        g.floorCleared[g.floor] = true;
        if (plan.zombies > 0) {
            g.coins += g.floor * 10;
            Play("solved");
            Say(g, TextFormat("Floor cleared! +%d coins", g.floor * 10), 4);
        }
    }

    // walk into the stairs to use them
    bool atTop = g.player.y < 24, atBottom = g.player.y > plan.height * GRID - 24;
    if (atTop && g.floor < TOP_FLOOR && fabsf(g.player.x - STAIRS_UP_X * GRID) < 44) {
        if (FloorIsClear(g)) ChangeFloor(g, g.floor + 1, false);
        else if (g.messageTimer <= 0) Say(g, g.solved[g.floor] ? "Locked! Beat all the zombies first" : "Locked! Solve this floor's puzzle to open the stairs", 2);
    }
    if (atTop && g.floor > 1 && fabsf(g.player.x - STAIRS_DOWN_X * GRID) < 44) ChangeFloor(g, g.floor - 1, true);
    if (atBottom && g.floor == 1 && fabsf(g.player.x - FRONT_DOOR_X * GRID) < 50) ChangeFloor(g, 0, false);
}

inline void DrawWall(const Rectangle& wall, const char* style) {
    float x = wall.x * GRID, y = wall.y * GRID, w = wall.width * GRID, h = wall.height * GRID;
    Texture2D& face = InsideArt(std::string("wall_") + style);
    DrawRectangle(x - 2, y - WALL_HEIGHT - 2, w + 4, h + WALL_HEIGHT + 4, { 27, 26, 38, 255 });
    DrawRectangle(x, y - WALL_HEIGHT, w, h, { 66, 70, 92, 255 });
    DrawRectangle(x + 2, y - WALL_HEIGHT + 2, w - 4, 3, { 98, 104, 132, 255 });
    for (float at = 0; at < w; at += GRID) {
        float piece = std::min(GRID, w - at);
        DrawTexturePro(face, { 0, 0, piece / ART_SCALE, (float)face.height }, { x + at, y + h - WALL_HEIGHT, piece, WALL_HEIGHT }, { 0, 0 }, 0, WHITE);
    }
}

typedef std::vector<std::pair<float, std::function<void()>>> Layers;

inline void DrawInside(const Game& g, Layers& layers) {
    const FloorPlan& plan = Plan(g.floor);
    float w = plan.width * GRID, h = plan.height * GRID;
    Texture2D& tile = InsideArt(std::string("floor_") + plan.style);
    for (int y = 0; y < plan.height; y++)
        for (int x = 0; x < plan.width; x++) DrawTextureEx(tile, { x * GRID, y * GRID }, 0, ART_SCALE, WHITE);

    // outer walls
    DrawWall({ 0, -0.5f, plan.width, 0.5f }, plan.style);
    DrawRectangleGradientV(0, 0, w, 26, Fade(BLACK, 0.3f), Fade(BLACK, 0));
    Color cap = { 66, 70, 92, 255 }, ink = { 27, 26, 38, 255 };
    DrawRectangle(-22, -WALL_HEIGHT - 26, 22, h + WALL_HEIGHT + 48, ink);
    DrawRectangle(-20, -WALL_HEIGHT - 24, 18, h + WALL_HEIGHT + 44, cap);
    DrawRectangle(w, -WALL_HEIGHT - 26, 22, h + WALL_HEIGHT + 48, ink);
    DrawRectangle(w + 2, -WALL_HEIGHT - 24, 18, h + WALL_HEIGHT + 44, cap);
    DrawRectangle(-22, h, w + 44, 22, ink);
    DrawRectangle(-20, h + 2, w + 40, 18, cap);

    if (g.floor < TOP_FLOOR) DrawArt(FloorIsClear(g) ? "inside/stairsup" : "inside/stairslocked", STAIRS_UP_X * GRID, 0);
    if (g.floor > 1) DrawArt("inside/stairsdown", STAIRS_DOWN_X * GRID, 0);
    else {
        DrawArt("inside/exitmat", FRONT_DOOR_X * GRID, h);
        DrawRectangle(FRONT_DOOR_X * GRID - 56, h, 112, 22, { 255, 240, 190, 255 });
    }

    // flat things on the floor first, then everything that stands up
    for (const Furniture& item : FurnitureOnFloor(g)) {
        float x = item.x * GRID, y = item.y * GRID;
        bool standing = SolidDepth(item.art) > 0 || item.art == "chair" || item.art == "balloons";
        if (standing) layers.push_back({ y - SolidDepth(item.art) / 2, [item, x, y] { DrawArt("inside/" + item.art, x, y + 2); } });
        else DrawArt("inside/" + item.art, x, y);
    }
    for (const Rectangle& wall : plan.walls) {
        layers.push_back({ (wall.y + wall.height) * GRID - 4, [wall, &plan] { DrawWall(wall, plan.style); } });
    }
}
