#pragma once
#include "shop.h"

// Every floor has one puzzle. Solving it and beating all the zombies opens the stairs.
//   1: door code made of little sums        4: repeat the jukebox song
//   2: switches in the right order          5: connect the wires
//   3: find the keycard                     6: count things in the room (and beat the boss)

const char* const COLOR_NAMES[] = { "YELLOW", "GREEN", "BLUE", "RED" };
const char* const SWITCH_ART[] = { "yellow", "green", "blue", "red" };
const char* const COLOR_RIDDLES[] = { "the SUN", "the GRASS", "the SKY", "a ripe TOMATO" };
const char* const PLACES[] = { "FIRST", "SECOND", "THIRD", "FOURTH" };

const char* const WIRE_NAMES[] = { "RED", "YELLOW", "BLUE", "GREEN", "PURPLE" };
const Color WIRE_COLORS[] = { { 226, 72, 61, 255 }, { 242, 193, 78, 255 }, { 74, 144, 224, 255 }, { 92, 184, 90, 255 }, { 176, 90, 208, 255 } };
const char* const SHAPE_NAMES[] = { "STAR", "CIRCLE", "SQUARE", "TRIANGLE", "DIAMOND" };

// Places to look for the keycard on the kitchen floor.
struct SearchSpot { const char* name; float x, y; const char* riddle; };
const SearchSpot SEARCH_SPOTS[] = {
    { "fridge",       7.5f, 1.3f,   "I hid the keycard somewhere COLD." },
    { "sink",         9.4f, 1.5f,   "I hid the keycard where the DISHES get washed." },
    { "stove",        13.2f, 1.5f,  "I hid the keycard somewhere HOT." },
    { "fridge",       18.8f, 1.3f,  "I hid the keycard somewhere COLD." },
    { "vending machine", 23, 1.4f,  "I hid the keycard behind the SNACKS." },
    { "stove",        1.5f, 7,      "I hid the keycard somewhere HOT." },
    { "sink",         1.5f, 10,     "I hid the keycard where the DISHES get washed." },
    { "boxes",        4, 19.2f,     "I hid the keycard with things packed for MOVING." },
    { "cabinet",      19.8f, 18.8f, "I hid the keycard where PAPERWORK is kept." },
    { "trash",        22.4f, 19.2f, "I hid the keycard where nobody wants to touch: the TRASH." }
};
const int SEARCH_SPOT_COUNT = 10;

enum ThingType { STORY, CLUE, PANEL_THING, SWITCH_THING, SEARCH_THING };

// Something the player can use by pressing E.
struct Thing {
    ThingType type;
    int id;
    std::string art;    // empty if it is already part of the furniture
    float x, y;         // in grid squares, below 0 means on the back wall
    std::string label;
};

inline std::vector<Thing> ThingsOnFloor(const Game& g) {
    std::vector<Thing> things;
    auto note = [&](ThingType type, int id, float x, float y) { things.push_back({ type, id, "note", x, y, "read the note" }); };
    if (g.floor == 1) {
        note(STORY, 0, 19.5f, 17.5f);
        note(CLUE, 0, 6.2f, 9.2f);
        note(CLUE, 1, 20.5f, 8.2f);
        note(CLUE, 2, 29.4f, 8);
        note(CLUE, 3, 6.6f, 16.4f);
        things.push_back({ PANEL_THING, 0, "keypad", 28.1f, -0.9f, "use the keypad" });
    }
    if (g.floor == 2) {
        note(STORY, 0, 6.2f, 3);
        note(CLUE, 0, 11.5f, 14.4f);
        note(CLUE, 1, 28.5f, 17);
        const float spots[] = { 6.3f, 17.3f, 21.4f, 28.35f };
        for (int i = 0; i < 4; i++) {
            things.push_back({ SWITCH_THING, i, std::string("switch_") + SWITCH_ART[i] + (g.switchOn[i] ? "_on" : ""), spots[i], -0.9f,
                               std::string("flip the ") + COLOR_NAMES[i] + " switch" });
        }
    }
    if (g.floor == 3) {
        note(STORY, 0, 5.5f, 5);
        note(CLUE, 0, 12, 10);
        for (int i = 0; i < SEARCH_SPOT_COUNT; i++) {
            if (!g.searched[i]) things.push_back({ SEARCH_THING, i, "", SEARCH_SPOTS[i].x, SEARCH_SPOTS[i].y, std::string("search the ") + SEARCH_SPOTS[i].name });
        }
        things.push_back({ PANEL_THING, 0, "cardreader", 28.1f, -0.9f, "use the card reader" });
    }
    if (g.floor == 4) {
        note(STORY, 0, 6.5f, 4);
        note(CLUE, 0, 18, 8.5f);
        things.push_back({ PANEL_THING, 0, "", 22.6f, 1.5f, "play the jukebox" });
    }
    if (g.floor == 5) {
        note(STORY, 0, 5.2f, 3.4f);
        note(CLUE, 0, 6.5f, 16.8f);
        note(CLUE, 1, 18.2f, 17.4f);
        note(CLUE, 2, 28, 15.4f);
        things.push_back({ PANEL_THING, 0, "fusebox", 27.6f, -0.7f, "open the fuse box" });
    }
    if (g.floor == 6) {
        note(STORY, 0, 8, 4);
        note(CLUE, 0, 17, 7);
        things.push_back({ PANEL_THING, 0, "keypad", 28.1f, -0.9f, "use the keypad" });
    }
    return things;
}

inline Vector2 ThingSpot(const Thing& thing) { return { thing.x * GRID, std::max(thing.y, 0.5f) * GRID }; }

// The thing close enough to use, or -1.
inline int NearestThing(const Game& g, const std::vector<Thing>& things) {
    int best = -1;
    float bestDistance = 78;
    for (int i = 0; i < (int)things.size(); i++) {
        float distance = Distance(g.player, ThingSpot(things[i]));
        if (distance < bestDistance) {
            bestDistance = distance;
            best = i;
        }
    }
    return best;
}

inline void Shuffle(int* list, int count) {
    for (int i = 0; i < count; i++) list[i] = i;
    for (int i = count - 1; i > 0; i--) std::swap(list[i], list[GetRandomValue(0, i)]);
}

// Makes new random puzzles for a new game.
inline void StartPuzzles(Game& g) {
    for (int& digit : g.lobbyCode) digit = GetRandomValue(2, 9);
    Shuffle(g.switchOrder, 4);
    g.cardSpot = GetRandomValue(0, SEARCH_SPOT_COUNT - 1);
    for (int& color : g.song) color = GetRandomValue(0, 3);
    Shuffle(g.wireGoal, 5);
    for (int& wire : g.wires) wire = -1;
    g.bossCounts[0] = GetRandomValue(2, 6);     // plants
    g.bossCounts[1] = GetRandomValue(1, 3);     // paintings
    g.bossCounts[2] = GetRandomValue(1, 4);     // clocks
    g.bossCounts[3] = GetRandomValue(1, 4);     // stools
}

inline void Read(Game& g, const std::string& title, const std::string& text) {
    g.panel = READING;
    Play("paper");
    g.readTitle = title;
    g.readText = text;
}

inline const char* StoryText(int floor) {
    static const char* stories[] = { "",
        "Sweetheart, the party is still on! We are all\nup on floor 7. The doors locked themselves\nwhen the power went out, so look for notes.\nPlease hurry.\n\n- Mom",
        "I had to restart the power on this floor.\nThe switches only work in one order, so I\nwrote it down in two notes in case I forget.\nI always forget.\n\n- Dad",
        "I dropped off the cake and nearly got eaten!\nBe careful when you search things in here.\nSome of the zombies like to hide.\n\n- Aunt Rosa",
        "Grandpa made the jukebox open the stairs.\nHe says music is the best lock there is.\nGrandma says he is a silly old man.\n\n- Your brother",
        "We crossed the wrong wires and got zapped.\nTwice. The notes in here say which wire goes\nto which shape. Read ALL of them first!\n\n- Uncle Sam",
        "The big one in the suit used to run this place.\nHe is slow, but he hits hard and spits acid.\nWe can hear you fighting! Almost there!\n\n- Your sister" };
    return stories[floor];
}

inline std::string ClueText(const Game& g, int id) {
    if (g.floor == 1) {
        int answer = g.lobbyCode[id], part = 1 + (id * 3 + answer) % (answer - 1);
        return TextFormat("STAIRS DOOR CODE\n\nThe %s number is  %d + %d", PLACES[id], part, answer - part);
    }
    if (g.floor == 2) {
        const int* order = g.switchOrder;
        if (id == 0) return TextFormat("TO RESTART THE POWER\n\n1st: the color of %s\n2nd: the color of %s\n\n(the rest is in my other note)", COLOR_RIDDLES[order[0]], COLOR_RIDDLES[order[1]]);
        return TextFormat("...AND THEN\n\n3rd: the color of %s\n4th: the color of %s", COLOR_RIDDLES[order[2]], COLOR_RIDDLES[order[3]]);
    }
    if (g.floor == 3) return std::string(SEARCH_SPOTS[g.cardSpot].riddle) + "\n\nUse it on the reader next to the stairs.\n- The Chef";
    if (g.floor == 4) return "THE JUKEBOX OPENS THE STAIRS\n\nWatch the colors light up, then press them\nin the same order. There are 3 rounds and\neach one is longer.";
    if (g.floor == 5) {
        std::string text = "FUSE BOX WIRING\n\n";
        for (int wire = id * 2; wire < std::min(id * 2 + 2, 5); wire++) text += TextFormat("%s goes to the %s\n", WIRE_NAMES[wire], SHAPE_NAMES[g.wireGoal[wire]]);
        return text;
    }
    return "MY SECRET DOOR CODE\n\nCount what is in this office:\n1st: PLANTS        2nd: PAINTINGS\n3rd: CLOCKS       4th: RED STOOLS\n\n- The Boss";
}

// Two hints for each floor. The second one gives the answer away.
inline std::string HintText(const Game& g, int level) {
    bool first = level == 1;
    switch (g.floor) {
        case 1: return first ? TextFormat("Four notes around the lobby each hide one number.\nDo the sum on each note, then type them in order.\n\nThe FIRST number is %d.", g.lobbyCode[0])
                             : TextFormat("The code is %d %d %d %d.", g.lobbyCode[0], g.lobbyCode[1], g.lobbyCode[2], g.lobbyCode[3]);
        case 2: return first ? TextFormat("Two notes in the front rooms tell you the order.\nFlip the switches on the back wall in order.\n\nStart with %s.", COLOR_NAMES[g.switchOrder[0]])
                             : TextFormat("The order is %s, %s, %s, %s.", COLOR_NAMES[g.switchOrder[0]], COLOR_NAMES[g.switchOrder[1]], COLOR_NAMES[g.switchOrder[2]], COLOR_NAMES[g.switchOrder[3]]);
        case 3: return first ? std::string("The chef left a riddle:\n\n") + SEARCH_SPOTS[g.cardSpot].riddle
                             : TextFormat("The keycard is in the %s by the %s wall,\non the %s side of the kitchen.", SEARCH_SPOTS[g.cardSpot].name,
                                          SEARCH_SPOTS[g.cardSpot].y < 3 ? "back" : SEARCH_SPOTS[g.cardSpot].y < 15 ? "left" : "front", SEARCH_SPOTS[g.cardSpot].x < 12 ? "left" : "right");
        case 4: return first ? TextFormat("The song always starts the same way.\n\nIt begins %s, %s, %s.", COLOR_NAMES[g.song[0]], COLOR_NAMES[g.song[1]], COLOR_NAMES[g.song[2]])
                             : TextFormat("The whole song is\n%s, %s, %s, %s, %s.", COLOR_NAMES[g.song[0]], COLOR_NAMES[g.song[1]], COLOR_NAMES[g.song[2]], COLOR_NAMES[g.song[3]], COLOR_NAMES[g.song[4]]);
        case 5: {
            std::string text = first ? "Three notes between the shelves say where wires go.\n\n" : "All the wires:\n\n";
            for (int wire = 0; wire < (first ? 2 : 5); wire++) text += TextFormat("%s goes to the %s\n", WIRE_NAMES[wire], SHAPE_NAMES[g.wireGoal[wire]]);
            return text;
        }
        case 6: return first ? TextFormat("Count the plants, paintings, clocks and red stools.\n\nThere are %d plants and %d paintings.", g.bossCounts[0], g.bossCounts[1])
                             : TextFormat("The code is %d %d %d %d.", g.bossCounts[0], g.bossCounts[1], g.bossCounts[2], g.bossCounts[3]);
    }
    return "";
}

inline void BuyHint(Game& g) {
    if (g.floor == 0 || g.floor == TOP_FLOOR || g.solved[g.floor]) {
        Say(g, "There is no puzzle to solve here", 2);
        return;
    }
    int& bought = g.hintsBought[g.floor];
    if (bought < 2) {
        if (g.coins < HINT_PRICE) {
            // hints you already paid for can be read again for free
            if (bought > 0) Read(g, "HINT 1", HintText(g, 1));
            Play("wrong");
            Say(g, TextFormat("You need %d more coins for a hint", HINT_PRICE - g.coins), 3);
            return;
        }
        g.coins -= HINT_PRICE;
        bought++;
    }
    Read(g, TextFormat("HINT %d OF 2", bought), HintText(g, bought));
}

inline void SolvePuzzle(Game& g) {
    g.solved[g.floor] = true;
    Play("solved");
    g.panel = NO_PANEL;
    Say(g, g.zombies.empty() ? "Puzzle solved!" : "Puzzle solved! Now beat the rest of the zombies", 4);
}

inline void SearchFor(Game& g, int spot) {
    g.searched[spot] = true;
    if (spot == g.cardSpot) {
        g.hasCard = true;
        Say(g, "You found the keycard! Use it next to the stairs", 4);
    }
    else if (!g.solved[3] && (spot * 7 + g.seed) % 4 == 0) {
        Vector2 at = { SEARCH_SPOTS[spot].x * GRID, SEARCH_SPOTS[spot].y * GRID + 26 };
        if (at.y > Plan(3).height * GRID - 40) at.y -= 110;
        g.zombies.push_back(MakeZombie(NORMAL, at, 3, 140));
        Say(g, "A zombie was hiding in there!", 3);
    }
    else {
        int found = GetRandomValue(2, 6);
        g.coins += found;
        Say(g, TextFormat("No keycard, but you found %d coins", found), 2);
    }
}

inline void FlipSwitch(Game& g, int color) {
    if (g.solved[2] || g.switchOn[color]) return;
    if (g.switchOrder[g.switchStep] == color) {
        g.switchOn[color] = true;
        g.switchStep++;
        if (g.switchStep == 4) SolvePuzzle(g);
        else Play("click");
        if (g.switchStep < 4) Say(g, "Click! The lights flicker...", 2);
    }
    else {
        for (bool& on : g.switchOn) on = false;
        g.switchStep = 0;
        Play("wrong");
        Say(g, "BZZT! Wrong order. All the switches turned off", 3);
    }
}

inline void UseThing(Game& g, const Thing& thing) {
    if (thing.type == STORY)             Read(g, "A NOTE FROM YOUR FAMILY", StoryText(g.floor));
    else if (thing.type == CLUE)         Read(g, "A CLUE", ClueText(g, thing.id));
    else if (thing.type == SWITCH_THING) FlipSwitch(g, thing.id);
    else if (thing.type == SEARCH_THING) SearchFor(g, thing.id);
    else if (g.solved[g.floor])          Say(g, "Already solved", 2);
    else if (g.floor == 3) {
        if (g.hasCard) SolvePuzzle(g);
        else Say(g, "You need a keycard", 2);
    }
    else {
        g.panel = g.floor == 4 ? JUKEBOX : g.floor == 5 ? WIRES : KEYPAD;
        g.typed.clear();
        g.pickedWire = -1;
        g.songRound = g.songStep = 0;
        g.songTimer = -0.6f;
        g.songPlaying = true;
    }
}

// ---- the puzzle screens

const Rectangle PUZZLE_PANEL = { 456, 153, 600, 600 };

inline Rectangle KeypadKey(int i) { return { PUZZLE_PANEL.x + 135 + (i % 3) * 115, PUZZLE_PANEL.y + 175 + (i / 3) * 98.0f, 100, 84 }; }
inline Rectangle SongButton(int i) { return { PUZZLE_PANEL.x + 90 + (i % 2) * 220, PUZZLE_PANEL.y + 120 + (i / 2) * 200.0f, 200, 180 }; }
inline Rectangle WireEnd(int side, int i) { return { PUZZLE_PANEL.x + (side == 0 ? 50 : 490), PUZZLE_PANEL.y + 120 + i * 80.0f, 60, 60 }; }

inline void UpdateKeypad(Game& g, const Input& in) {
    int pressed = in.number;
    for (int i = 0; i < 12; i++) {
        if (!in.firePressed || !CheckCollisionPointRec(in.mouse, KeypadKey(i))) continue;
        if (i == 9) g.typed.clear();
        else if (i == 11) {
            if (!g.typed.empty()) g.typed.pop_back();
        }
        else pressed = i == 10 ? 0 : i + 1;
    }
    if (pressed < 0) return;
    g.typed += (char)('0' + pressed);
    Play("click");
    if (g.typed.size() < 4) return;
    const int* code = g.floor == 1 ? g.lobbyCode : g.bossCounts;
    bool right = true;
    for (int i = 0; i < 4; i++) right = right && g.typed[i] - '0' == code[i];
    g.typed.clear();
    if (right) SolvePuzzle(g);
    else {
        Play("wrong");
        Say(g, "Wrong code", 2);
    }
}

const float NOTE_SECONDS = 0.65f;

inline void UpdateJukebox(Game& g, const Input& in, float dt) {
    int length = g.songRound + 3;
    g.songTimer += dt;
    if (g.songPlaying) {
        // play each note at the moment its color lights up
        int step = (int)floorf(g.songTimer / NOTE_SECONDS), before = (int)floorf((g.songTimer - dt) / NOTE_SECONDS);
        if (step != before && step >= 0 && step < length) Play(TextFormat("note%d", g.song[step]));
        if (g.songTimer >= length * NOTE_SECONDS) {
            g.songPlaying = false;
            g.songStep = 0;
            g.songTimer = 1;
        }
        return;
    }
    int pressed = in.number >= 1 && in.number <= 4 ? in.number - 1 : -1;
    for (int i = 0; i < 4; i++) {
        if (in.firePressed && CheckCollisionPointRec(in.mouse, SongButton(i))) pressed = i;
    }
    if (pressed < 0) return;
    g.songPressed = pressed;
    Play(TextFormat("note%d", pressed));
    g.songTimer = 0;
    if (g.song[g.songStep] != pressed) {
        Play("wrong");
        Say(g, "Wrong color! Watch again", 2);
        g.songPlaying = true;
        g.songTimer = -1.0f;
        return;
    }
    g.songStep++;
    if (g.songStep < length) return;
    if (++g.songRound == 3) SolvePuzzle(g);
    else {
        Say(g, "Right! Here comes a longer one", 2);
        g.songPlaying = true;
        g.songTimer = -1.0f;
    }
}

inline void UpdateWires(Game& g, const Input& in) {
    if (!in.firePressed) return;
    for (int i = 0; i < 5; i++) {
        if (CheckCollisionPointRec(in.mouse, WireEnd(0, i))) {
            g.pickedWire = i;
            g.wires[i] = -1;
        }
        if (g.pickedWire >= 0 && CheckCollisionPointRec(in.mouse, WireEnd(1, i))) {
            for (int& wire : g.wires) if (wire == i) wire = -1;     // only one wire fits in each hole
            g.wires[g.pickedWire] = i;
            g.pickedWire = -1;
        }
    }
    int connected = 0, right = 0;
    for (int i = 0; i < 5; i++) {
        connected += g.wires[i] >= 0;
        right += g.wires[i] == g.wireGoal[i];
    }
    if (connected < 5) return;
    if (right == 5) SolvePuzzle(g);
    else {
        for (int& wire : g.wires) wire = -1;
        g.panel = NO_PANEL;
        g.damageCooldown = 0;
        HurtPlayer(g, 10);
        Say(g, "ZAP! Those wires were wrong", 3);
    }
}

// The game is paused while a note or puzzle is open.
inline void UpdatePanel(Game& g, const Input& in, float dt) {
    bool clickedAway = in.firePressed && !CheckCollisionPointRec(in.mouse, PUZZLE_PANEL);
    bool done = g.panel == READING && (in.firePressed || in.enter);
    if (in.back || in.use || clickedAway || done) {
        g.panel = NO_PANEL;
        return;
    }
    if (g.panel == KEYPAD)       UpdateKeypad(g, in);
    else if (g.panel == JUKEBOX) UpdateJukebox(g, in, dt);
    else if (g.panel == WIRES)   UpdateWires(g, in);
}

inline void DrawTextInBox(const char* text, Rectangle box, int size, Color color) {
    DrawText(text, box.x + (box.width - MeasureText(text, size)) / 2, box.y + (box.height - size) / 2, size, color);
}

inline void DrawShape(int shape, Vector2 at, Color color) {
    if (shape == 0) {
        for (int i = 0; i < 5; i++) {
            // each point of the star is one triangle
            float a = -PI / 2 + i * 2 * PI / 5;
            Vector2 tip = { at.x + cosf(a) * 24, at.y + sinf(a) * 24 };
            Vector2 left = { at.x + cosf(a - PI / 5) * 11, at.y + sinf(a - PI / 5) * 11 }, right = { at.x + cosf(a + PI / 5) * 11, at.y + sinf(a + PI / 5) * 11 };
            DrawTriangle(tip, left, right, color);
            DrawTriangle(at, right, left, color);
        }
    }
    else if (shape == 1) DrawCircleV(at, 20, color);
    else if (shape == 2) DrawRectangle(at.x - 18, at.y - 18, 36, 36, color);
    else if (shape == 3) DrawPoly(at, 3, 24, -90, color);
    else                 DrawPoly(at, 4, 24, 0, color);
}

inline void DrawPuzzlePanel(const Game& g, Vector2 mouse) {
    DrawRectangle(0, 0, SCREEN_W, SCREEN_H, Fade(BLACK, 0.55f));
    if (g.panel == READING) {
        Rectangle paper = { 376, 233, 760, 420 };
        DrawPanel(paper, { 255, 246, 210, 255 }, { 120, 96, 60, 255 });
        DrawText(g.readTitle.c_str(), paper.x + 40, paper.y + 34, 28, { 150, 70, 40, 255 });
        DrawRectangle(paper.x + 40, paper.y + 72, paper.width - 80, 3, { 220, 200, 150, 255 });
        int y = paper.y + 96;
        std::string line;
        for (char letter : g.readText + "\n") {
            if (letter != '\n') { line += letter; continue; }
            DrawText(line.c_str(), paper.x + 40, y, 24, { 60, 48, 40, 255 });
            y += 34;
            line.clear();
        }
        DrawText("E or click to close", paper.x + 40, paper.y + paper.height - 38, 18, { 150, 130, 100, 255 });
        return;
    }

    DrawPanel(PUZZLE_PANEL, PANEL, PANEL_EDGE);
    if (g.panel == KEYPAD) {
        DrawTextInBox("ENTER THE CODE", { PUZZLE_PANEL.x, PUZZLE_PANEL.y + 20, PUZZLE_PANEL.width, 40 }, 28, WHITE);
        Rectangle screen = { PUZZLE_PANEL.x + 135, PUZZLE_PANEL.y + 78, 330, 76 };
        DrawPanel(screen, { 24, 48, 36, 255 }, PANEL_EDGE);
        std::string shown = g.typed + std::string(4 - g.typed.size(), '_');
        for (int i = 0; i < 4; i++) DrawText(TextFormat("%c", shown[i]), screen.x + 60 + i * 58, screen.y + 16, 48, { 130, 240, 140, 255 });
        for (int i = 0; i < 12; i++) {
            Rectangle key = KeypadKey(i);
            DrawPanel(key, CheckCollisionPointRec(mouse, key) ? CARD_HOVER : CARD, PANEL_EDGE);
            DrawTextInBox(i == 9 ? "C" : i == 11 ? "<" : TextFormat("%d", i == 10 ? 0 : i + 1), key, 36, WHITE);
        }
    }
    else if (g.panel == JUKEBOX) {
        const char* title = g.songPlaying ? "WATCH THE COLORS" : "YOUR TURN!";
        DrawTextInBox(TextFormat("ROUND %d OF 3:  %s", std::min(g.songRound + 1, 3), title), { PUZZLE_PANEL.x, PUZZLE_PANEL.y + 40, PUZZLE_PANEL.width, 40 }, 28, WHITE);
        const Color colors[] = { WIRE_COLORS[1], WIRE_COLORS[3], WIRE_COLORS[2], WIRE_COLORS[0] };
        int lit = -1;
        if (g.songPlaying && g.songTimer >= 0) {
            int step = (int)(g.songTimer / NOTE_SECONDS);
            if (step < g.songRound + 3 && g.songTimer - step * NOTE_SECONDS < NOTE_SECONDS * 0.7f) lit = g.song[step];
        }
        if (!g.songPlaying && g.songTimer < 0.2f) lit = g.songPressed;
        for (int i = 0; i < 4; i++) {
            Rectangle button = SongButton(i);
            Color color = lit == i ? colors[i] : ColorBrightness(colors[i], -0.62f);
            if (!g.songPlaying && lit != i && CheckCollisionPointRec(mouse, button)) color = ColorBrightness(colors[i], -0.4f);
            DrawPanel(button, color, lit == i ? WHITE : PANEL_EDGE);
            DrawTextInBox(TextFormat("%d", i + 1), button, 40, Fade(WHITE, lit == i ? 1.0f : 0.5f));
        }
    }
    else if (g.panel == WIRES) {
        DrawTextInBox("CONNECT THE WIRES", { PUZZLE_PANEL.x, PUZZLE_PANEL.y + 30, PUZZLE_PANEL.width, 40 }, 28, WHITE);
        DrawTextInBox("Click a color, then the shape it goes to", { PUZZLE_PANEL.x, PUZZLE_PANEL.y + 68, PUZZLE_PANEL.width, 30 }, 18, LIGHTGRAY);
        for (int i = 0; i < 5; i++) {
            Rectangle left = WireEnd(0, i), right = WireEnd(1, i);
            DrawPanel(left, WIRE_COLORS[i], g.pickedWire == i ? WHITE : PANEL_EDGE);
            if (g.wires[i] < 0 && g.pickedWire != i) DrawText(WIRE_NAMES[i], left.x + 72, left.y + 20, 18, Fade(WHITE, 0.7f));
            DrawPanel(right, CheckCollisionPointRec(mouse, right) ? CARD_HOVER : CARD, PANEL_EDGE);
            DrawShape(i, { right.x + 30, right.y + 30 }, WHITE);
        }
        for (int i = 0; i < 5; i++) {
            Vector2 from = { WireEnd(0, i).x + 60, WireEnd(0, i).y + 30 };
            if (g.wires[i] >= 0) DrawLineBezier(from, { WireEnd(1, g.wires[i]).x, WireEnd(1, g.wires[i]).y + 30 }, 8, WIRE_COLORS[i]);
            else if (g.pickedWire == i) DrawLineBezier(from, mouse, 8, WIRE_COLORS[i]);
        }
    }
    DrawTextInBox("Esc to close", { PUZZLE_PANEL.x, PUZZLE_PANEL.y + PUZZLE_PANEL.height - 34, PUZZLE_PANEL.width, 20 }, 16, LIGHTGRAY);
}

inline void DrawThings(const Game& g, Layers& layers) {
    for (const Thing& thing : ThingsOnFloor(g)) {
        float x = thing.x * GRID, y = thing.y * GRID;
        bool hanging = thing.y < 0;
        if (!thing.art.empty()) {
            if (hanging) DrawArt("inside/" + thing.art, x, y);
            else layers.push_back({ y - 20, [thing, x, y] { DrawArt("inside/" + thing.art, x, y); } });
        }
        if (g.solved[g.floor] && thing.type != STORY) continue;
        if (thing.type == SEARCH_THING || thing.type == SWITCH_THING) continue;
        // a bouncing marker so important things are easy to spot
        float top = y - (thing.art.empty() ? 140 : thing.art == "note" ? 44 : thing.art == "fusebox" ? 92 : 64) + sinf(g.gameTime * 5 + x) * 4;
        layers.push_back({ 100000, [x, top] {
            DrawTriangle({ x - 11, top - 12 }, { x, top + 3 }, { x + 11, top - 12 }, { 27, 26, 38, 255 });
            DrawTriangle({ x - 7, top - 10 }, { x, top }, { x + 7, top - 10 }, { 255, 220, 90, 255 });
        } });
    }
}
