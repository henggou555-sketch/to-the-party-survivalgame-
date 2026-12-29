#include "raylib.h"
#include "game/game.h"

Input ReadInput() {
    Input in;
    if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP))    in.move.y -= 1;
    if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN))  in.move.y += 1;
    if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))  in.move.x -= 1;
    if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) in.move.x += 1;
    in.mouse = GetMousePosition();
    in.firePressed = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
    in.fireDown = IsMouseButtonDown(MOUSE_BUTTON_LEFT);
    in.reload = IsKeyPressed(KEY_R);
    in.enter = IsKeyPressed(KEY_ENTER);
    in.shop = IsKeyPressed(KEY_B);
    in.hint = IsKeyPressed(KEY_H);
    in.heal = IsKeyPressed(KEY_F);
    in.use = IsKeyPressed(KEY_E);
    in.mute = IsKeyPressed(KEY_M);
    in.back = IsKeyPressed(KEY_ESCAPE);
    for (int i = 0; i <= 9; i++) {
        if (IsKeyPressed(KEY_ZERO + i) || IsKeyPressed(KEY_KP_0 + i)) in.number = i;
    }
    return in;
}

int main() {
    InitWindow(SCREEN_W, SCREEN_H, "Khenggou's game");
    InitAudioDevice();
    LoadAssets();
    SetTargetFPS(60);
    SetExitKey(KEY_NULL);   // Escape closes menus instead of the whole game

    Game game;
    StartGame(game);
    game.onTitle = true;
    while (!WindowShouldClose() && !game.quit) {
        Input in = ReadInput();
        UpdateGame(game, in, GetFrameTime());
        BeginDrawing();
        DrawGame(game, in.mouse);
        EndDrawing();
    }

    UnloadAssets();
    ResetGround(0);
    CloseAudioDevice();
    CloseWindow();
    return 0;
}
