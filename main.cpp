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
    in.reload = IsKeyPressed(KEY_R);
    in.enter = IsKeyPressed(KEY_ENTER);
    return in;
}

int main() {
    InitWindow(SCREEN_W, SCREEN_H, "Khenggou's game");
    InitAudioDevice();
    LoadAssets();
    SetTargetFPS(60);

    Game game;
    StartGame(game);
    while (!WindowShouldClose()) {
        UpdateGame(game, ReadInput(), GetFrameTime());
        BeginDrawing();
        DrawGame(game);
        EndDrawing();
    }

    UnloadAssets();
    ResetGround(0);
    CloseAudioDevice();
    CloseWindow();
    return 0;
}
