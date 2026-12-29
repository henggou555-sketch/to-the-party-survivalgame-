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
    bool isSpitter;
    float shootTimer;
    int health;
};

struct Coin {
    Vector2 position;
    int value;
    bool active;
};

struct Gun {
    const char* name;
    int magazineSize;
    int damage;
    int price;
};

int main() {
    const int screenWidth = 1512;
    const int screenHeight = 906;
    InitWindow(screenWidth, screenHeight, "Khenggou's game");
    InitAudioDevice();
    Sound gunSound = LoadSound("driken5482-retro-laser-1-236669.mp3");

    // 0 = down, 1 = up, 2 = left, 3 = right
    Texture2D playerSprites[4][3] = {
        { LoadTexture("player/looking at us standing still.png"),
          LoadTexture("player/looking at us walking.png"),
          LoadTexture("player/looking at us walking2.png") },
        { LoadTexture("player/looking away standing still.png"),
          LoadTexture("player/looking away walking.png"),
          LoadTexture("player/looking away walking2.png") },
        { LoadTexture("player/looking left standing.png"),
          LoadTexture("player/looking left walking.png"),
          LoadTexture("player/looking left standing.png") },
        { LoadTexture("player/looking right standing.png"),
          LoadTexture("player/looking right walking.png"),
          LoadTexture("player/looking right standing.png") }
    };
    int facing = 0;
    float walkTimer = 0.0f;

    Vector2 playerPosition = { (float)screenWidth / 2.0f, (float)screenHeight / 2.0f};
    float playerSpeed = 400.0f;
    int playerRadius = 20;

    Camera2D camera = { 0 };
    camera.offset = { screenWidth / 2.0f, screenHeight / 2.0f };
    camera.target = playerPosition;
    camera.zoom = 1.0f;
    int tileSize = 100;
    float despawnDistance = 1500.0f;
    float zombieDespawnDistance = 2000.0f;

    int maxHealth = 100;
    int currentHealth = maxHealth;
    int zombieDamage = 10;

    std::vector<Bullet> acidShots;
    float acidSpeed = 500.0f;
    int acidRadius = 8;
    int acidDamage = 15;
    float acidShootInterval = 2.0f;
    float spitterRange = 350.0f;
    float damageCooldown = 0.0f;
    float damageCooldownTime = 1.0f;
    bool gameOver = false;

    std::vector<Gun> guns = {
        { "Pistol",       12, 1, 0   },
        { "Rifle",        20, 2, 20  },
        { "SMG",          35, 2, 50  },
        { "Machine Gun",  60, 3, 100 },
        { "Minigun",     120, 4, 200 }
    };
    int currentGun = 0;

    int coins = 0;
    std::vector<Coin> droppedCoins;
    int coinRadius = 10;

    float gameTime = 0.0f;
    float healthIncreaseTime = 15.0f;

    int maxBullets = guns[currentGun].magazineSize;
    int currentBullets = maxBullets;

    std::vector<Bullet> bullets;
    float bulletSpeed = 2000.0f;

    std::vector<Zombie> zombies;
    float spawnTimer = 0.0f;
    float spawnInterval = 2.0f;

    Vector2 ammoBarPosition = { 20, 20 };
    int ammoBarWidth = 200;
    int ammoBarHeight = 20;

    Vector2 healthBarPosition = { 20, 65 };
    int healthBarWidth = 200;
    int healthBarHeight = 20;

    SetTargetFPS(60);
    while (!WindowShouldClose()) {
        float deltaTime = GetFrameTime();

        if (gameOver) deltaTime = 0.0f;

        if (gameOver) {
            if (IsKeyPressed(KEY_B) && currentGun + 1 < (int)guns.size()) {
                int nextPrice = guns[currentGun + 1].price;
                if (coins >= nextPrice) {
                    coins -= nextPrice;
                    currentGun++;
                }
            }

            if (IsKeyPressed(KEY_ENTER)) {
                playerPosition = { (float)screenWidth / 2.0f, (float)screenHeight / 2.0f};
                currentHealth = maxHealth;
                damageCooldown = 0.0f;
                maxBullets = guns[currentGun].magazineSize;
                currentBullets = maxBullets;
                bullets.clear();
                zombies.clear();
                acidShots.clear();
                droppedCoins.clear();
                spawnTimer = 0.0f;
                gameTime = 0.0f;
                gameOver = false;
            }
        }

        gameTime += deltaTime;

        if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP))    playerPosition.y -= playerSpeed * deltaTime;
        if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN))  playerPosition.y += playerSpeed * deltaTime;
        if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))  playerPosition.x -= playerSpeed * deltaTime;
        if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) playerPosition.x += playerSpeed * deltaTime;

        int frame = 0;
        if (!gameOver) {
            bool moving = true;
            if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))       facing = 2;
            else if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) facing = 3;
            else if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP))    facing = 1;
            else if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN))  facing = 0;
            else moving = false;

            if (moving) {
                walkTimer += deltaTime;
                frame = 1 + (int)(walkTimer / 0.15f) % 2;
            }
            else {
                walkTimer = 0.0f;
            }
        }

        camera.target = playerPosition;

        // edges of what the camera can see, in world coordinates
        float viewLeft = playerPosition.x - screenWidth / 2.0f;
        float viewTop = playerPosition.y - screenHeight / 2.0f;
        float viewRight = viewLeft + screenWidth;
        float viewBottom = viewTop + screenHeight;

        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && currentBullets > 0 && !gameOver) {
            Vector2 mousePosition = GetScreenToWorld2D(GetMousePosition(), camera);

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
            PlaySound(gunSound);
        }

        if (IsKeyPressed(KEY_R)) {
            currentBullets = maxBullets;
        }

        spawnTimer += deltaTime;
        if (spawnTimer >= spawnInterval) {
            spawnTimer = 0.0f;

            Vector2 spawnPosition;
            int side = GetRandomValue(0, 3);
            float randomX = viewLeft + GetRandomValue(0, screenWidth);
            float randomY = viewTop + GetRandomValue(0, screenHeight);
            if (side == 0)      spawnPosition = { randomX, viewTop - 30 };
            else if (side == 1) spawnPosition = { randomX, viewBottom + 30 };
            else if (side == 2) spawnPosition = { viewLeft - 30, randomY };
            else                spawnPosition = { viewRight + 30, randomY };

            bool spitter = (GetRandomValue(1, 4) == 1);

            int zombieHealth = 1 + (int)(gameTime / healthIncreaseTime);

            Zombie newZombie = {
                .position = spawnPosition,
                .speed = spitter ? 120.0f : 200.0f,
                .radius = 18,
                .alive = true,
                .isSpitter = spitter,
                .shootTimer = 0.0f,
                .health = zombieHealth
            };
            zombies.push_back(newZombie);
        }

        for (auto& zombie : zombies) {
            if (zombie.alive) {
                float dirX = playerPosition.x - zombie.position.x;
                float dirY = playerPosition.y - zombie.position.y;
                float dist = sqrtf(dirX * dirX + dirY * dirY);

                if (dist > zombieDespawnDistance) {
                    zombie.alive = false;
                    continue;
                }

                bool shouldMove = !zombie.isSpitter || dist > spitterRange;

                if (dist > 0 && shouldMove) {
                    zombie.position.x += (dirX / dist) * zombie.speed * deltaTime;
                    zombie.position.y += (dirY / dist) * zombie.speed * deltaTime;
                }

                if (zombie.isSpitter && dist <= spitterRange && dist > 0) {
                    zombie.shootTimer += deltaTime;
                    if (zombie.shootTimer >= acidShootInterval) {
                        zombie.shootTimer = 0.0f;

                        Bullet newAcid = {
                            .position = zombie.position,
                            .speed = { (dirX / dist) * acidSpeed, (dirY / dist) * acidSpeed },
                            .active = true
                        };
                        acidShots.push_back(newAcid);
                    }
                }
            }
        }

        for (auto& acid : acidShots) {
            if (!acid.active) continue;

            acid.position.x += acid.speed.x * deltaTime;
            acid.position.y += acid.speed.y * deltaTime;

            float ax = acid.position.x - playerPosition.x;
            float ay = acid.position.y - playerPosition.y;
            float acidDistance = sqrtf(ax * ax + ay * ay);

            if (acidDistance > despawnDistance) {
                acid.active = false;
                continue;
            }

            if (acidDistance < (acidRadius + playerRadius)) {
                acid.active = false;
                if (damageCooldown <= 0 && !gameOver) {
                    currentHealth -= acidDamage;
                    damageCooldown = damageCooldownTime;

                    if (currentHealth <= 0) {
                        currentHealth = 0;
                        gameOver = true;
                    }
                }
            }
        }

        if (damageCooldown > 0) damageCooldown -= deltaTime;

        for (auto& zombie : zombies) {
            if (!zombie.alive) continue;

            float px = playerPosition.x - zombie.position.x;
            float py = playerPosition.y - zombie.position.y;
            float playerDistance = sqrtf(px * px + py * py);

            if (playerDistance < (playerRadius + zombie.radius) && damageCooldown <= 0 && !gameOver) {
                currentHealth -= zombieDamage;
                damageCooldown = damageCooldownTime;

                if (currentHealth <= 0) {
                    currentHealth = 0;
                    gameOver = true;
                }
            }
        }

        for (size_t i = 0; i < zombies.size(); i++) {
            for (size_t j = i + 1; j < zombies.size(); j++) {
                float zx = zombies[j].position.x - zombies[i].position.x;
                float zy = zombies[j].position.y - zombies[i].position.y;
                float zombieDistance = sqrtf(zx * zx + zy * zy);
                float minDistance = zombies[i].radius + zombies[j].radius;

                if (zombieDistance < minDistance && zombieDistance > 0) {
                    float overlap = minDistance - zombieDistance;
                    float pushX = (zx / zombieDistance) * (overlap / 2);
                    float pushY = (zy / zombieDistance) * (overlap / 2);

                    zombies[i].position.x -= pushX;
                    zombies[i].position.y -= pushY;
                    zombies[j].position.x += pushX;
                    zombies[j].position.y += pushY;
                }
            }
        }

        for (auto& zombie : zombies) {
            float px = zombie.position.x - playerPosition.x;
            float py = zombie.position.y - playerPosition.y;
            float playerDistance = sqrtf(px * px + py * py);
            float minDistance = playerRadius + zombie.radius;

            if (playerDistance < minDistance && playerDistance > 0) {
                zombie.position.x = playerPosition.x + (px / playerDistance) * minDistance;
                zombie.position.y = playerPosition.y + (py / playerDistance) * minDistance;
            }
        }

        for (size_t i = 0; i < bullets.size(); i++) {
            if (bullets[i].active) {
                bullets[i].position.x += bullets[i].speed.x * deltaTime;
                bullets[i].position.y += bullets[i].speed.y * deltaTime;

                float bx = bullets[i].position.x - playerPosition.x;
                float by = bullets[i].position.y - playerPosition.y;
                if (sqrtf(bx * bx + by * by) > despawnDistance) {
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
                    zombie.health -= guns[currentGun].damage;

                    if (zombie.health <= 0) {
                        zombie.alive = false;

                        Coin newCoin = {
                            .position = zombie.position,
                            .value = zombie.isSpitter ? 3 : 1,
                            .active = true
                        };
                        droppedCoins.push_back(newCoin);
                    }
                    break;
                }
            }
        }

        for (auto& coin : droppedCoins) {
            if (!coin.active) continue;

            float cx = coin.position.x - playerPosition.x;
            float cy = coin.position.y - playerPosition.y;
            float coinDistance = sqrtf(cx * cx + cy * cy);

            if (coinDistance < (coinRadius + playerRadius) && !gameOver) {
                coins += coin.value;
                coin.active = false;
            }
        }

        for (auto it = bullets.begin(); it != bullets.end();) {
            if (!it->active) { it = bullets.erase(it); }
            else { ++it; }
        }
        for (auto it = droppedCoins.begin(); it != droppedCoins.end();) {
            if (!it->active) { it = droppedCoins.erase(it); }
            else { ++it; }
        }
        for (auto it = acidShots.begin(); it != acidShots.end();) {
            if (!it->active) { it = acidShots.erase(it); }
            else { ++it; }
        }
        for (auto it = zombies.begin(); it != zombies.end();) {
            if (!it->alive) { it = zombies.erase(it); }
            else { ++it; }
        }

        float ammoPercentage = (float)currentBullets / (float)maxBullets;
        int currentAmmoBarWidth = (int)(ammoBarWidth * ammoPercentage);

        float healthPercentage = (float)currentHealth / (float)maxHealth;
        int currentHealthBarWidth = (int)(healthBarWidth * healthPercentage);

        BeginDrawing();
        ClearBackground(RAYWHITE);

        BeginMode2D(camera);

        // only draw the ground tiles on screen, so the world never ends
        int firstTileX = (int)floorf(viewLeft / tileSize);
        int lastTileX = (int)floorf(viewRight / tileSize);
        int firstTileY = (int)floorf(viewTop / tileSize);
        int lastTileY = (int)floorf(viewBottom / tileSize);
        for (int tx = firstTileX; tx <= lastTileX; tx++) {
            for (int ty = firstTileY; ty <= lastTileY; ty++) {
                // same tile always gets the same number, so the ground stays the same when you come back
                unsigned int tileNumber = ((unsigned int)tx * 73856093u) ^ ((unsigned int)ty * 19349663u);
                if (tileNumber % 7 == 0) {
                    DrawRectangle(tx * tileSize, ty * tileSize, tileSize, tileSize, Fade(GREEN, 0.15f));
                }
                DrawRectangleLines(tx * tileSize, ty * tileSize, tileSize, tileSize, Fade(LIGHTGRAY, 0.5f));
            }
        }

        for (const auto& coin : droppedCoins) {
            if (coin.active) {
                DrawCircleV(coin.position, coinRadius, GOLD);
                DrawCircleLines(coin.position.x, coin.position.y, coinRadius, ORANGE);
            }
        }

        for (const auto& zombie : zombies) {
            if (zombie.alive) {
                Color zombieColor = zombie.isSpitter ? PURPLE : DARKGREEN;
                DrawCircleV(zombie.position, zombie.radius, zombieColor);
                DrawText(TextFormat("%d", zombie.health), zombie.position.x - 5, zombie.position.y - 7, 14, WHITE);
            }
        }
        for (const auto& acid : acidShots) {
            if (acid.active) {
                DrawCircleV(acid.position, acidRadius, LIME);
            }
        }
        for (const auto& bullet : bullets) {
            if (bullet.active) {
                DrawCircleV(bullet.position, 5, MAROON);
            }
        }
        Color playerTint = (damageCooldown > 0) ? RED : WHITE;
        DrawTextureV(playerSprites[facing][frame], { playerPosition.x - 48, playerPosition.y - 48 }, playerTint);

        EndMode2D();

        DrawRectangleV(ammoBarPosition, {(float)ammoBarWidth, (float)ammoBarHeight}, LIGHTGRAY);
        Color ammoColor = (currentBullets <= 3) ? ORANGE : GOLD;
        DrawRectangle(ammoBarPosition.x, ammoBarPosition.y, currentAmmoBarWidth, ammoBarHeight, ammoColor);
        DrawRectangleLines(ammoBarPosition.x, ammoBarPosition.y, ammoBarWidth, ammoBarHeight, BLACK);
        DrawText(TextFormat("AMMO: %d / %d", currentBullets, maxBullets),
                 ammoBarPosition.x + ammoBarWidth + 15, ammoBarPosition.y, 18, DARKGRAY);

        if (currentBullets == 0) {
            DrawText("OUT OF AMMO! PRESS 'R' TO RELOAD", ammoBarPosition.x, ammoBarPosition.y + ammoBarHeight + 5, 14, RED);
        }

        DrawRectangleV(healthBarPosition, {(float)healthBarWidth, (float)healthBarHeight}, LIGHTGRAY);
        Color healthColor = (currentHealth <= 30) ? RED : GREEN;
        DrawRectangle(healthBarPosition.x, healthBarPosition.y, currentHealthBarWidth, healthBarHeight, healthColor);
        DrawRectangleLines(healthBarPosition.x, healthBarPosition.y, healthBarWidth, healthBarHeight, BLACK);
        DrawText(TextFormat("HP: %d / %d", currentHealth, maxHealth),
                 healthBarPosition.x + healthBarWidth + 15, healthBarPosition.y, 18, DARKGRAY);

        DrawText(TextFormat("COINS: %d", coins), healthBarPosition.x, healthBarPosition.y + 35, 18, DARKGRAY);
        DrawText(TextFormat("GUN: %s (dmg %d)", guns[currentGun].name, guns[currentGun].damage),
                 healthBarPosition.x, healthBarPosition.y + 60, 18, DARKGRAY);
        DrawText(TextFormat("TIME: %d", (int)gameTime), healthBarPosition.x, healthBarPosition.y + 85, 18, DARKGRAY);

        if (gameOver) {
            DrawText("GAME OVER", screenWidth / 2 - MeasureText("GAME OVER", 60) / 2, screenHeight / 2 - 30, 60, RED);

            const char* shopText;
            if (currentGun + 1 < (int)guns.size()) {
                Gun nextGun = guns[currentGun + 1];
                shopText = TextFormat("PRESS 'B' TO BUY %s (%d ammo, dmg %d) FOR %d COINS",
                                      nextGun.name, nextGun.magazineSize, nextGun.damage, nextGun.price);
            }
            else {
                shopText = "YOU HAVE THE BEST GUN!";
            }
            Color shopColor = (currentGun + 1 < (int)guns.size() && coins >= guns[currentGun + 1].price) ? DARKGREEN : DARKGRAY;
            DrawText(shopText, screenWidth / 2 - MeasureText(shopText, 22) / 2, screenHeight / 2 + 50, 22, shopColor);
            DrawText("PRESS ENTER TO PLAY AGAIN", screenWidth / 2 - MeasureText("PRESS ENTER TO PLAY AGAIN", 22) / 2,
                     screenHeight / 2 + 90, 22, DARKGRAY);
        }
        EndDrawing();
    }

    for (auto& direction : playerSprites) {
        for (auto& sprite : direction) UnloadTexture(sprite);
    }
    UnloadSound(gunSound);
    CloseAudioDevice();
    CloseWindow();
    return 0;
}
