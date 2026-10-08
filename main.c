#include "raylib.h"

int main() {
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(800, 600, "Khengou's game");   

    const int screenWidth = GetScreenWidth();
    const int screenHeight = GetScreenHeight();
    float sprpx = screenWidth / 2.0f;      
    float sprpy = screenHeight / 2.0f;
    float maxbullets = 100.0f;
    float bullets = 100.0f;

    Vector2 ammoBarPosition = { 50, 50 };
    int ammoBarWidth = 300;
    int ammoBarHeight = 300 / 10; 
    

    SetTargetFPS(60);  
    while (!WindowShouldClose()) {
        if (IsKeyDown(KEY_LEFT)) sprpx -= 5.0f;
        if (IsKeyDown(KEY_RIGHT)) sprpx += 5.0f;
        if (IsKeyDown(KEY_UP)) sprpy -= 5.0f;
        if (IsKeyDown(KEY_DOWN)) sprpy += 5.0f;
        if (IsKeyPressed(KEY_SPACE) && bullets > 0) {
            bullets -= 15.0f;
            if (bullets < 0) bullets = 0;
        }
        if (IsKeyPressed(KEY_R)) {
            bullets = maxbullets;
        }
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && bullets > 0) {
            bullets -= 15.0f;
            if (bullets < 0) bullets = 0;
        }
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawRectangle(sprpx, sprpy, 50, 50, BLUE);
        DrawRectangle(ammoBarPosition.x, ammoBarPosition.y, ammoBarWidth, ammoBarHeight, LIGHTGRAY);
        DrawRectangle(ammoBarPosition.x, ammoBarPosition.y, (int)(ammoBarWidth * (bullets / maxbullets)), ammoBarHeight, RED);
        DrawRectangleLines(ammoBarPosition.x, ammoBarPosition.y, ammoBarWidth, ammoBarHeight, BLACK);
        DrawText("POPOPOPOPOPOPOPOPOPOPOPO", 200, 200, 50, RED);
        DrawText("Khengou's game", 200, 100, 40, LIGHTGRAY);
        EndDrawing();
        
    }
}