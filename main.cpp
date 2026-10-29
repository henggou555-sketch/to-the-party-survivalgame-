#include "raylib.h"
#include <vector>
#include <cmath>

struct Bullet {
    Vector2 position;
    Vector2 speed;
    bool active;
};

struct Zombie {
    Vector2 position;
    float speed;
    int radius;
    bool alive;
};

int main() {
    const int screenWidth = 1512;
    const int screenHeight = 906;
    InitWindow(screenWidth, screenHeight, "Khenggou's game");

    Vector2 playerPosition = { (float)screenWidth / 2.0f, (float)screenHeight / 2.0f};
    float playerSpeed = 400.0f;
    int playerRadius = 20;

    int maxBullets = 12;
    int currentBullets = maxBullets;

    std::vector<Bullet> bullets;
    float bulletSpeed = 2000.0f;

    std::vector<Zombie> zombies;
    float spawnTimer = 0.0f;
    float spawnInterval = 2.0f;

    Vector2 ammoBarPosition = { 20, 20 };
    int ammoBarWidth = 200;
    int ammoBarHeight = 20;

    SetTargetFPS(60);
    while (!WindowShouldClose()) {
        float deltaTime = GetFrameTime();

        if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP))    playerPosition.y -= playerSpeed * deltaTime;
        if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN))  playerPosition.y += playerSpeed * deltaTime;
        if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))  playerPosition.x -= playerSpeed * deltaTime;
        if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) playerPosition.x += playerSpeed * deltaTime;

        if (playerPosition.y < playerRadius) playerPosition.y = playerRadius;
        if (playerPosition.y > screenHeight - playerRadius) playerPosition.y = screenHeight - playerRadius;
        if (playerPosition.x < playerRadius) playerPosition.x = playerRadius;
        if (playerPosition.x > screenWidth - playerRadius) playerPosition.x = screenWidth - playerRadius;

        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && currentBullets > 0) {
            Vector2 mousePosition = GetMousePosition();

            float directionX = mousePosition.x - playerPosition.x;
            float directionY = mousePosition.y - playerPosition.y;
            float distance = sqrtf(directionX * directionX + directionY * directionY);
            if (distance == 0) distance = 1.0f;

            float unitX = directionX / distance;
            float unitY = directionY / distance;

            Bullet newBullet = {
                .position = { playerPosition.x, playerPosition.y},
                .speed = { unitX * bulletSpeed, unitY * bulletSpeed },
                .active = true
            };
            bullets.push_back(newBullet);
            currentBullets--;
        }

        if (IsKeyPressed(KEY_R)) {
            currentBullets = maxBullets;
        }

        spawnTimer += deltaTime;
        if (spawnTimer >= spawnInterval) {
            spawnTimer = 0.0f;

            Vector2 spawnPosition;
            int side = GetRandomValue(0, 3);
            if (side == 0)      spawnPosition = { (float)GetRandomValue(0, screenWidth), -30.0f };                 
            else if (side == 1) spawnPosition = { (float)GetRandomValue(0, screenWidth), (float)screenHeight + 30 }; 
            else if (side == 2) spawnPosition = { -30.0f, (float)GetRandomValue(0, screenHeight) };                 
            else                spawnPosition = { (float)screenWidth + 30, (float)GetRandomValue(0, screenHeight) };  

            Zombie newZombie = {
                .position = spawnPosition,
                .speed = 200.0f,
                .radius = 18,
                .alive = true
            };
            zombies.push_back(newZombie);
        }

        for (auto& zombie : zombies) {
            if (zombie.alive) {
                float dirX = playerPosition.x - zombie.position.x;
                float dirY = playerPosition.y - zombie.position.y;
                float dist = sqrtf(dirX * dirX + dirY * dirY);

                if (dist > 0) {
                    zombie.position.x += (dirX / dist) * zombie.speed * deltaTime;
                    zombie.position.y += (dirY / dist) * zombie.speed * deltaTime;
                }
            }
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

        for (auto& bullet : bullets) {
            if (!bullet.active) continue;

            for (auto& zombie : zombies) {
                if (!zombie.alive) continue;

                float dx = bullet.position.x - zombie.position.x;
                float dy = bullet.position.y - zombie.position.y;
                float hitDistance = sqrtf(dx * dx + dy * dy);

                if (hitDistance < (12 + zombie.radius)) {
                    bullet.active = false;
                    zombie.alive = false;
                    break;
                }
            }
        }

        for (auto it = bullets.begin(); it != bullets.end();) {
            if (!it->active) { it = bullets.erase(it); }
            else { ++it; }
        }
        for (auto it = zombies.begin(); it != zombies.end();) {
            if (!it->alive) { it = zombies.erase(it); }
            else { ++it; }
        }

        float ammoPercentage = (float)currentBullets / (float)maxBullets;
        int currentAmmoBarWidth = (int)(ammoBarWidth * ammoPercentage);

        BeginDrawing();
        ClearBackground(RAYWHITE);

        for (const auto& zombie : zombies) {
            if (zombie.alive) {
                DrawCircleV(zombie.position, zombie.radius, DARKGREEN);
            }
        }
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

    CloseWindow();
    return 0;
}
