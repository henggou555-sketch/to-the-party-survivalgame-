#pragma once
#include "floors.h"
#include "outside.h"
#include "menus.h"

inline void StartGame(Game& g) {
    StopSound(GetSound("party"));
    g = Game();
    g.seed = GetRandomValue(1, 1000000000);
    // about one minute of walking, in a random direction
    float angle = GetRandomValue(0, 359) * DEG2RAD;
    g.officeDoor = { floorf(cosf(angle) * 15000), floorf(sinf(angle) * 15000) };
    g.camera.offset = { SCREEN_W / 2.0f, SCREEN_H / 2.0f };
    g.camera.zoom = 1.0f;
    g.camera.target = g.player;
    ResetGround(g.seed);
    StartPuzzles(g);
    Say(g, "Follow the arrow to the office. Your family is at the party on the top floor!", 7);
}

inline void MovePlayer(Game& g, const Input& in, float dt) {
    float length = sqrtf(in.move.x * in.move.x + in.move.y * in.move.y);
    g.frame = 0;
    if (length > 0) {
        // dividing by the length keeps diagonals the same speed
        g.player.x += in.move.x / length * g.playerSpeed * dt;
        g.player.y += in.move.y / length * g.playerSpeed * dt;
        if (in.move.x < 0)      g.facing = 2;
        else if (in.move.x > 0) g.facing = 3;
        else if (in.move.y < 0) g.facing = 1;
        else                    g.facing = 0;
        g.walkTimer += dt;
        g.frame = 1 + (int)(g.walkTimer / 0.15f) % 2;
    }
    else {
        g.walkTimer = 0;
    }
    StayOutOfSolids(g, g.player, g.playerRadius);
}

inline void MoveCamera(Game& g) {
    g.camera.target = { floorf(g.player.x), floorf(g.player.y - BODY_HEIGHT) };
    if (g.floor > 0) {
        // do not show too much of the darkness around the room
        const float edge = 70;
        float w = Plan(g.floor).width * GRID, h = Plan(g.floor).height * GRID;
        float spaceX = std::max(0.0f, (w + edge * 2 - SCREEN_W) / 2), spaceY = std::max(0.0f, (h + WALL_HEIGHT + edge * 2 - SCREEN_H) / 2);
        g.camera.target.x = floorf(std::clamp(g.camera.target.x, w / 2 - spaceX, w / 2 + spaceX));
        g.camera.target.y = floorf(std::clamp(g.camera.target.y, (h - WALL_HEIGHT) / 2 - spaceY, (h - WALL_HEIGHT) / 2 + spaceY));
        return;
    }
    // look up at the office when the player gets close to it
    float close = 1.0f - std::clamp((Distance(g.player, g.officeDoor) - 200) / 900, 0.0f, 1.0f);
    g.camera.target.y -= floorf(close * 230);
}

inline void SpawnOutsideZombies(Game& g, float dt) {
    g.spawnTimer += dt;
    if (g.spawnTimer < 2.0f || g.zombies.size() >= 25) return;
    g.spawnTimer = 0;
    float x = g.player.x + GetRandomValue(-SCREEN_W / 2, SCREEN_W / 2), y = g.player.y + GetRandomValue(-SCREEN_H / 2, SCREEN_H / 2);
    int side = GetRandomValue(0, 3);
    if (side == 0)      y = g.player.y - SCREEN_H / 2.0f - 60;
    else if (side == 1) y = g.player.y + SCREEN_H / 2.0f + 90;
    else if (side == 2) x = g.player.x - SCREEN_W / 2.0f - 60;
    else                x = g.player.x + SCREEN_W / 2.0f + 60;
    if (InsideSolid(g, { x, y }, 20)) return;
    bool spitter = GetRandomValue(1, 4) == 1;
    int health = std::min(1 + (int)(g.gameTime / 30), 4);
    g.zombies.push_back(MakeZombie(spitter ? SPITTER : NORMAL, { x, y }, health, spitter ? 120 : 180));
}

// The title screen looks at the front of the office.
inline void ShowOfficeOnTitle(Game& g) {
    g.player = { g.officeDoor.x + sinf(g.gameTime * 0.3f) * 60, g.officeDoor.y + 130 };
    g.camera.target = { floorf(g.player.x), floorf(g.officeDoor.y - 190) };
}

// After dying you start this floor again. You keep your guns but lose a quarter of your coins.
inline void TryAgain(Game& g) {
    g.gameOver = false;
    g.health = g.maxHealth;
    g.damageCooldown = 0;
    g.loaded[0] = GUNS[0].magazineSize;
    g.coins -= g.coins / 4;
    EnterFloor(g, g.floor, false);
}

inline void UpdateGame(Game& g, const Input& in, float dt) {
    dt = std::min(dt, 0.05f);
    if (in.mute) SetMasterVolume(GetMasterVolume() > 0 ? 0 : 1);
    if (g.onTitle) {
        g.gameTime += dt;
        ShowOfficeOnTitle(g);
        int clicked = ClickedMenu(in, 2);
        if (clicked == 0 || in.enter) StartGame(g);
        if (clicked == 1) g.quit = true;
        return;
    }
    if (g.paused) {
        int clicked = ClickedMenu(in, 3);
        if (clicked == 0 || in.back) g.paused = false;
        if (clicked == 1) StartGame(g);
        if (clicked == 2) g.quit = true;
        return;
    }
    if (g.messageTimer > 0) g.messageTimer -= dt;
    if (g.won) {
        g.partyTimer += dt;
        if (!IsSoundPlaying(GetSound("party"))) Play("party");
        if (in.enter) StartGame(g);
        return;
    }
    if (g.gameOver) {
        if (in.enter) TryAgain(g);
        return;
    }
    if (g.fade != NO_FADE) {
        UpdateFade(g, dt);
        MoveCamera(g);
        return;
    }
    if (g.shopOpen) {
        UpdateShop(g, in);
        return;
    }
    if (g.panel != NO_PANEL) {
        UpdatePanel(g, in, dt);
        return;
    }
    bool clickedShop = in.firePressed && CheckCollisionPointRec(in.mouse, SHOP_BUTTON);
    bool clickedHint = in.firePressed && CheckCollisionPointRec(in.mouse, HINT_BUTTON);
    if (in.back || (in.firePressed && CheckCollisionPointRec(in.mouse, PAUSE_BUTTON))) {
        g.paused = true;
        return;
    }
    if (in.shop || clickedShop) {
        g.shopOpen = true;
        return;
    }
    if (in.hint || clickedHint) {
        BuyHint(g);
        return;
    }

    g.gameTime += dt;
    if (g.fireTimer > 0) g.fireTimer -= dt;
    if (g.damageCooldown > 0) g.damageCooldown -= dt;

    if (g.floor == 0) FindOutsideSolids(g);
    else              FindInsideSolids(g);
    MovePlayer(g, in, dt);
    MoveCamera(g);

    g.path.timer -= dt;
    if (g.path.timer <= 0) {
        g.path.timer = 0.25f;
        if (g.floor == 0) UpdatePathGrid(g, { g.player.x - 1200, g.player.y - 900 }, 75, 57);
        else UpdatePathGrid(g, { 0, 0 }, (int)(Plan(g.floor).width * GRID / PathGrid::CELL), (int)(Plan(g.floor).height * GRID / PathGrid::CELL));
    }

    if (in.number >= 1 && in.number <= GUN_COUNT && g.ownsGun[in.number - 1]) g.gun = in.number - 1;
    if (in.heal) UseBandage(g);
    if (in.reload) Reload(g);
    Shoot(g, in);
    UpdateZombies(g, dt);
    UpdateBullets(g, dt);
    PickUpCoins(g);
    CleanUp(g);

    if (g.floor > 0) {
        UpdateFloor(g, dt);
        if (g.floor == TOP_FLOOR) UpdateParty(g, dt);
        if (in.use && !g.gameOver) {
            std::vector<Thing> things = ThingsOnFloor(g);
            int nearest = NearestThing(g, things);
            if (nearest >= 0) UseThing(g, things[nearest]);
        }
    }
    else {
        SpawnOutsideZombies(g, dt);
        if (AtOfficeDoor(g)) ChangeFloor(g, 1, false);
    }
}

inline void DrawWorld(const Game& g) {
    // things lower on the screen are closer to us, so draw from top to bottom
    Layers layers;
    if (g.floor > 0) {
        DrawInside(g, layers);
        DrawThings(g, layers);
        if (g.floor == TOP_FLOOR) DrawFamily(g, layers);
    }
    else {
        DrawGround(g);
        for (const Prop& prop : PropsNear(g, g.player)) {
            layers.push_back({ prop.position.y - prop.depth / 2, [prop] { DrawArt(prop.art, prop.position.x, prop.position.y); } });
        }
        layers.push_back({ g.officeDoor.y, [&g] { DrawOffice(g); } });
    }
    for (const Coin& coin : g.droppedCoins) layers.push_back({ coin.position.y - 10, [&] { DrawCoin(coin, g.gameTime); } });
    for (const Zombie& zombie : g.zombies) layers.push_back({ zombie.position.y, [&] { DrawZombie(zombie); } });
    if (!g.onTitle) layers.push_back({ g.player.y, [&g] { DrawPlayer(g); } });
    std::stable_sort(layers.begin(), layers.end(), [](const auto& a, const auto& b) { return a.first < b.first; });
    for (auto& layer : layers) layer.second();

    for (const Bullet& acid : g.acid) {
        DrawCircle(acid.position.x, acid.position.y - BODY_HEIGHT, 9, { 60, 90, 20, 255 });
        DrawCircle(acid.position.x, acid.position.y - BODY_HEIGHT, 7, LIME);
    }
    for (const Bullet& bullet : g.bullets) {
        DrawRectangle(bullet.position.x - 4, bullet.position.y - BODY_HEIGHT - 4, 8, 8, { 60, 40, 20, 255 });
        DrawRectangle(bullet.position.x - 3, bullet.position.y - BODY_HEIGHT - 3, 6, 6, { 255, 220, 110, 255 });
    }
}

inline void DrawCenteredText(const char* text, int y, int size, Color color) {
    int x = SCREEN_W / 2 - MeasureText(text, size) / 2;
    DrawText(text, x + 2, y + 2, size, Fade(BLACK, 0.6f));
    DrawText(text, x, y, size, color);
}

inline void DrawBar(int x, int y, float full, Color color, const char* label) {
    DrawRectangle(x, y, 220, 24, { 27, 26, 38, 255 });
    DrawRectangle(x + 3, y + 3, 214, 18, { 70, 72, 88, 255 });
    DrawRectangle(x + 3, y + 3, (int)(214 * full), 18, color);
    DrawRectangle(x + 3, y + 3, (int)(214 * full), 5, Fade(WHITE, 0.25f));
    DrawText(label, x + 10, y + 4, 18, WHITE);
}

inline void DrawHud(const Game& g) {
    DrawRectangleRounded({ 10, 10, 244, 172 }, 0.1f, 4, Fade(BLACK, 0.45f));
    DrawBar(20, 20, (float)g.health / g.maxHealth, g.health <= 30 ? RED : Color{ 86, 176, 74, 255 }, TextFormat("HP %d", g.health));
    DrawBar(20, 52, (float)g.loaded[g.gun] / GUNS[g.gun].magazineSize, { 214, 152, 48, 255 },
            g.gun == 0 ? TextFormat("AMMO %d / %d", g.loaded[0], GUNS[0].magazineSize) : TextFormat("AMMO %d  (+%d)", g.loaded[g.gun], g.spareAmmo));
    DrawText(TextFormat("COINS: %d", g.coins), 22, 86, 20, GOLD);
    DrawText(TextFormat("GUN: %s", GUNS[g.gun].name), 22, 110, 18, WHITE);
    DrawText(TextFormat("TIME: %d   KILLS: %d", (int)g.gameTime, g.kills), 22, 132, 18, WHITE);
    if (g.floor > 0) {
        const char* where = TextFormat("FLOOR %d / %d   %s", g.floor, TOP_FLOOR, Plan(g.floor).name);
        DrawRectangleRounded({ SCREEN_W / 2 - 230, 8, 460, 62 }, 0.25f, 4, Fade(BLACK, 0.5f));
        DrawCenteredText(where, 16, 24, WHITE);
        if (g.floor < TOP_FLOOR) {
            const char* puzzle = g.solved[g.floor] ? "PUZZLE: SOLVED" : "PUZZLE: NOT SOLVED";
            if (g.floorCleared[g.floor]) DrawCenteredText("THE STAIRS ARE OPEN!", 46, 18, { 140, 230, 120, 255 });
            else DrawCenteredText(TextFormat("ZOMBIES LEFT: %d     %s", (int)g.zombies.size(), puzzle), 46, 18, { 255, 170, 130, 255 });
        }
        for (const Zombie& zombie : g.zombies) {
            if (zombie.type != BOSS || !zombie.awake) continue;
            DrawRectangle(SCREEN_W / 2 - 304, 76, 608, 26, { 27, 26, 38, 255 });
            DrawRectangle(SCREEN_W / 2 - 300, 80, 600 * zombie.health / zombie.maxHealth, 18, { 200, 50, 50, 255 });
            DrawCenteredText("THE BOSS", 80, 18, WHITE);
        }
        std::vector<Thing> things = ThingsOnFloor(g);
        int nearest = NearestThing(g, things);
        if (nearest >= 0 && g.panel == NO_PANEL && !g.shopOpen) {
            const char* prompt = TextFormat("E: %s", things[nearest].label.c_str());
            Vector2 spot = GetWorldToScreen2D({ g.player.x, g.player.y + 44 }, g.camera);
            int width = MeasureText(prompt, 20);
            DrawRectangleRounded({ spot.x - width / 2 - 10, spot.y, width + 20.0f, 30 }, 0.4f, 4, Fade(BLACK, 0.7f));
            DrawText(prompt, spot.x - width / 2, spot.y + 5, 20, { 255, 226, 122, 255 });
        }
    }
    DrawText(TextFormat("BANDAGES: %d  (F)", g.bandages), 22, 154, 18, WHITE);
    if (g.loaded[g.gun] == 0) DrawCenteredText("PRESS R TO RELOAD", SCREEN_H / 2 + 70, 22, { 255, 120, 90, 255 });
    if (g.messageTimer > 0 && !g.paused) DrawCenteredText(g.message.c_str(), SCREEN_H - 90, 24, WHITE);
}

inline void DrawGame(const Game& g, Vector2 mouse) {
    ClearBackground({ 20, 20, 28, 255 });
    BeginMode2D(g.camera);
    DrawWorld(g);
    EndMode2D();
    if (g.onTitle) {
        DrawTitleScreen(g, mouse);
        return;
    }
    if (g.floor == 0) DrawOfficeArrow(g);
    if (!g.won) {
        DrawSideButtons(g, mouse);
        DrawPauseButton(mouse);
    }
    if (g.shopOpen) DrawShop(g, mouse);
    if (g.panel != NO_PANEL) DrawPuzzlePanel(g, mouse);
    DrawHud(g);
    if (g.partyTimer > 0) DrawConfetti(g);
    if (g.won) {
        DrawRectangle(0, 0, SCREEN_W, SCREEN_H, Fade(BLACK, 0.55f));
        DrawCenteredText("YOU MADE IT TO THE PARTY!", 270, 64, { 255, 226, 122, 255 });
        DrawCenteredText(TextFormat("TIME  %d:%02d", (int)g.gameTime / 60, (int)g.gameTime % 60), 390, 36, WHITE);
        DrawCenteredText(TextFormat("ZOMBIES BEATEN  %d", g.kills), 440, 36, WHITE);
        DrawCenteredText(TextFormat("COINS LEFT  %d", g.coins), 490, 36, GOLD);
        DrawCenteredText("PRESS ENTER TO PLAY AGAIN", 600, 26, WHITE);
    }
    if (g.fade != NO_FADE) {
        float dark = std::min(g.fadeTimer / FADE_SECONDS, 1.0f);
        DrawRectangle(0, 0, SCREEN_W, SCREEN_H, Fade(BLACK, g.fade == FADE_OUT ? dark : 1 - dark));
    }
    if (g.gameOver) {
        DrawRectangle(0, 0, SCREEN_W, SCREEN_H, Fade(BLACK, 0.6f));
        DrawCenteredText("GAME OVER", SCREEN_H / 2 - 60, 60, RED);
        DrawCenteredText("PRESS ENTER TO TRY THIS FLOOR AGAIN", SCREEN_H / 2 + 20, 24, WHITE);
    }
    if (g.paused) DrawPauseMenu(g, mouse);
}
