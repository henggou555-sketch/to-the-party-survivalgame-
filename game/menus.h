#pragma once
#include "party.h"

// The title screen and the pause menu.
const Rectangle PAUSE_BUTTON = { SCREEN_W - 96.0f, 20, 76, 56 };

inline Rectangle MenuButton(int i) { return { SCREEN_W / 2 - 170.0f, 430 + i * 84.0f, 340, 66 }; }

inline int ClickedMenu(const Input& in, int count) {
    for (int i = 0; i < count; i++) {
        if (in.firePressed && CheckCollisionPointRec(in.mouse, MenuButton(i))) return i;
    }
    return -1;
}

inline void DrawMenuButtons(std::vector<const char*> labels, Vector2 mouse) {
    for (int i = 0; i < (int)labels.size(); i++) {
        Rectangle button = MenuButton(i);
        DrawPanel(button, CheckCollisionPointRec(mouse, button) ? CARD_HOVER : CARD, PANEL_EDGE);
        DrawTextInBox(labels[i], button, 30, WHITE);
    }
}

inline void DrawControls(int y) {
    const char* lines[] = { "WASD or arrows: move        Mouse: aim and shoot        R: reload        E: use and read",
                            "1 to 5: change gun        F: bandage        B: shop        H: hint        M: sound        Esc: pause" };
    for (int i = 0; i < 2; i++) {
        int x = SCREEN_W / 2 - MeasureText(lines[i], 20) / 2;
        DrawText(lines[i], x + 2, y + i * 32 + 2, 20, BLACK);
        DrawText(lines[i], x, y + i * 32, 20, WHITE);
    }
}

inline void DrawBigTitle(const char* text, int y, int size, Color color) {
    int x = SCREEN_W / 2 - MeasureText(text, size) / 2;
    DrawText(text, x + 6, y + 6, size, { 27, 26, 38, 255 });
    DrawText(text, x, y, size, color);
}

inline void DrawTitleScreen(const Game& g, Vector2 mouse) {
    DrawRectangle(0, 0, SCREEN_W, SCREEN_H, Fade(BLACK, 0.45f));
    DrawBigTitle("TO THE PARTY", 150, 120, { 255, 226, 122, 255 });
    DrawBigTitle("Your family is on the top floor. So are the zombies.", 300, 28, WHITE);
    DrawMenuButtons({ "PLAY", "QUIT" }, mouse);
    DrawControls(SCREEN_H - 130);
}

inline void DrawPauseMenu(const Game& g, Vector2 mouse) {
    DrawRectangle(0, 0, SCREEN_W, SCREEN_H, Fade(BLACK, 0.6f));
    DrawBigTitle("PAUSED", 220, 90, WHITE);
    DrawMenuButtons({ "KEEP PLAYING", "START OVER", "QUIT" }, mouse);
    DrawControls(SCREEN_H - 130);
}

inline void DrawPauseButton(Vector2 mouse) {
    DrawPanel(PAUSE_BUTTON, CheckCollisionPointRec(mouse, PAUSE_BUTTON) ? CARD_HOVER : CARD, PANEL_EDGE);
    DrawRectangle(PAUSE_BUTTON.x + 26, PAUSE_BUTTON.y + 16, 8, 24, WHITE);
    DrawRectangle(PAUSE_BUTTON.x + 42, PAUSE_BUTTON.y + 16, 8, 24, WHITE);
}
