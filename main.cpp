#include "raylib.h"
#include <vector>
#include <cmath>

int main() {
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    const int screenWidth = 800;
    const int screenHeight = 450;
    InitWindow(screenWidth, screenHeight, "Khenggou's game");

struct Bullet {
        Vector2 position;
        Vector2 speed;
        bool active;
    };

    Vector2 playerPosition = { screenWidth / 2.0f, (float)screenHeight / 2.0f};
    float playerSpeed = 500.0f;
    int playerRadius = 20;

    int maxBullets = 12;
    int currentBullets = maxBullets;

    std::vector<Bullet> bullets;
    float bulletSpeed = 500.0f;

    Vector2 ammoBarPosition = { 20, 20 };
    int ammoBarWidth = 200;
    int ammoBarHeight = 20;


    SetTargetFPS(60);
    while (!WindowShouldClose()) {
        float deltaTime = GetFrameTime();
        if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP)) playerPosition.y -= playerSpeed * deltaTime;
        if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN)) playerPosition.y += playerSpeed * deltaTime;
        if (playerPosition.y < playerRadius) playerPosition.y = playerRadius;
        if (playerPosition.y > screenHeight - playerRadius) playerPosition.y = screenHeight - playerRadius;

        if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)) playerPosition.x -= playerSpeed * deltaTime;
        if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) playerPosition.x += playerSpeed * deltaTime;
        if (playerPosition.x < playerRadius) playerPosition.x = playerRadius;
        if (playerPosition.x > screenWidth - playerRadius) playerPosition.x = screenWidth - playerRadius;

        if ((IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) && currentBullets > 0) {

            Vector2 MousePosition = GetMousePosition();

            float directionX = MousePosition.x - playerPosition.x;
            float directionY = MousePosition.y - playerPosition.y;
            float distance = sqrtf(directionX * directionX + directionY * directionY);
            if (distance == 0) distance = 1.0f;
            Vector2 calculatedSpeed = {
                (directionX / distance) * bulletSpeed,
                (directionY / distance) * bulletSpeed
            };
            Bullet newBullet = {
                .position = { playerPosition.x + playerRadius, playerPosition.y },
                .speed = calculatedSpeed,
                .active = true
            };
            bullets.push_back(newBullet);
            currentBullets--; 
        }
        for (size_t i = 0; i < bullets.size(); i++) {
            if (bullets[i].active) {

                bullets[i].position.x += bullets[i].speed.x * deltaTime;
                bullets[i].position.y += bullets[i].speed.y * deltaTime;

                if (bullets[i].position.x < 0 || bullets[i].position.x > screenWidth ||
                    bullets[i].position.y < 0 || bullets[i].position.y > screenHeight) {
                    bullets[i].active = false;
                }
            }
        }
        for (auto it = bullets.begin(); it != bullets.end();) {
            if (!it->active) {
                it = bullets.erase(it); 
            } else {
                ++it;
            }
        }
        float ammoPercentage = (float)currentBullets / (float)maxBullets;
        int currentAmmoBarWidth = (int)(ammoBarWidth * ammoPercentage);

        if (IsKeyPressed(KEY_R)) {
            currentBullets = maxBullets;
        }
        BeginDrawing();
        ClearBackground(RAYWHITE);
        for (const auto& bullet : bullets) {
                if (bullet.active) {
                    DrawCircleV(bullet.position, 5, MAROON);
                }
            }
        DrawCircleV(playerPosition, playerRadius, BLUE);
        DrawRectangleV(ammoBarPosition, {(float)ammoBarWidth, (float)ammoBarHeight}, LIGHTGRAY);
        Color ammoColor = (currentBullets <= 3) ? ORANGE : GOLD;
            DrawRectangle(ammoBarPosition.x, ammoBarPosition.y, currentAmmoBarWidth, ammoBarHeight, ammoColor);
        DrawRectangleLines(ammoBarPosition.x, ammoBarPosition.y, ammoBarWidth, ammoBarHeight, BLACK);
        DrawText(TextFormat("AMMO: %d / %d", currentBullets, maxBullets), 
                     ammoBarPosition.x + ammoBarWidth + 15, ammoBarPosition.y, 18, DARKGRAY);
                     
            if (currentBullets == 0) {
                DrawText("OUT OF AMMO! PRESS 'R' TO RELOAD", ammoBarPosition.x, ammoBarPosition.y + ammoBarHeight + 5, 14, RED);
            }
        EndDrawing();
        
    }
}