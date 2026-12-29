#pragma once
#include "raylib.h"
#include <string>
#include <vector>

const int SCREEN_W = 1512;
const int SCREEN_H = 906;
const float ART_SCALE = 2.0f;      // one art pixel covers 2x2 screen pixels, same as the player images
const float BODY_HEIGHT = 22.0f;   // bullets fly this far above the ground

// Everything the player pressed this frame.
struct Input {
    Vector2 move = { 0, 0 };
    Vector2 mouse = { 0, 0 };
    bool firePressed = false;
    bool fireDown = false;
    bool reload = false;
    bool enter = false;
    bool shop = false;
    bool hint = false;
    bool heal = false;
    bool use = false;
    bool mute = false;
    bool back = false;      // Escape
    int number = -1;        // number key 0 to 9
};

struct Bullet {
    Vector2 position;
    Vector2 speed;
    int damage;
    bool active;
};

enum ZombieType { NORMAL, SPITTER, BOSS };

struct Zombie {
    Vector2 position;
    float speed;
    int radius;
    bool alive;
    ZombieType type;
    float shootTimer;
    int health;
    int maxHealth;
    int facing;         // 0 = down, 1 = up, 2 = left, 3 = right
    float walkTimer;
    float hurtTimer;
    float groanTimer;
    bool awake;         // sleeping zombies stand still until they notice the player
};

struct Coin {
    Vector2 position;
    int value;
    int ammo;           // more than 0 if this is dropped ammo instead of a coin
    bool active;
};

struct Gun {
    const char* name;
    int magazineSize;
    int damage;
    int price;
    float fireDelay;    // seconds between shots
    bool automatic;     // keeps shooting while the mouse is held
};

const Gun GUNS[] = {
    { "Pistol",       12, 1, 0,   0.12f, false },
    { "Rifle",        20, 2, 75,  0.10f, false },
    { "SMG",          35, 2, 150, 0.10f, true },
    { "Machine Gun",  60, 3, 300, 0.09f, true },
    { "Minigun",     120, 4, 600, 0.05f, true }
};
const int GUN_COUNT = 5;

// Grid that tells zombies which way to walk to get around walls.
struct PathGrid {
    static const int CELL = 32;
    Vector2 origin = { 0, 0 };
    int cols = 0, rows = 0;
    std::vector<int> steps;     // steps to reach the player, -1 = blocked
    float timer = 0.0f;
};

// Which window is open on top of the game.
enum Panel { NO_PANEL, READING, KEYPAD, JUKEBOX, WIRES };

enum FadeState { NO_FADE, FADE_OUT, FADE_IN };

struct Game {
    bool onTitle = false, paused = false, quit = false;

    // player
    Vector2 player = { 0, 0 };  // the spot on the ground between the player's feet
    float playerSpeed = 250.0f;
    float playerRadius = 16.0f;
    int health = 100, maxHealth = 100;
    float damageCooldown = 0.0f;
    int facing = 0, frame = 0;
    float walkTimer = 0.0f;
    bool gameOver = false;

    // guns and money
    int gun = 0;
    bool ownsGun[GUN_COUNT] = { true };
    int loaded[GUN_COUNT] = { 12 };     // bullets in each gun
    int spareAmmo = 0;                  // the pistol does not need any
    float fireTimer = 0.0f;
    int bandages = 0;
    bool shopOpen = false;
    int coins = 0;
    int kills = 0;

    // the office
    int floor = 0;              // 0 = outside
    bool floorCleared[8] = {};
    FadeState fade = NO_FADE;
    float fadeTimer = 0.0f;
    int nextFloor = 0;
    bool nextFromAbove = false;

    // puzzles
    bool solved[8] = {};
    int hintsBought[8] = {};
    Panel panel = NO_PANEL;
    std::string readTitle, readText;
    std::string typed;                  // numbers typed on the keypad
    int lobbyCode[4] = {};
    int switchOrder[4] = {}, switchStep = 0;
    bool switchOn[4] = {};
    int cardSpot = 0;
    bool searched[10] = {}, hasCard = false;
    int song[5] = {}, songRound = 0, songStep = 0, songPressed = 0;
    float songTimer = 0.0f;
    bool songPlaying = false;
    int wireGoal[5] = {}, wires[5] = {}, pickedWire = -1;
    int bossCounts[4] = {};             // plants, paintings, clocks, stools

    // the party
    float partyTimer = 0.0f;
    bool won = false;

    // world
    unsigned int seed = 1;
    Vector2 officeDoor = { 0, 0 };
    float gameTime = 0.0f;
    float spawnTimer = 0.0f;
    Camera2D camera = { 0 };

    std::vector<Zombie> zombies;
    std::vector<Bullet> bullets, acid;
    std::vector<Coin> droppedCoins;
    std::vector<Rectangle> solids;  // things nobody can walk through, near the player
    PathGrid path;

    std::string message;
    float messageTimer = 0.0f;
};

inline void Say(Game& g, const std::string& text, float seconds = 3.0f) {
    g.message = text;
    g.messageTimer = seconds;
}
