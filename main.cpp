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
    bool isSpitter;   // true = acid zombie that shoots, false = normal zombie
    float shootTimer; // counts up, when it reaches acidShootInterval the spitter shoots
    int health;       // how many damage points it takes to kill this zombie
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

    Vector2 playerPosition = { (float)screenWidth / 2.0f, (float)screenHeight / 2.0f};
    float playerSpeed = 400.0f;
    int playerRadius = 20;

    // player health: maxHealth is the full amount, currentHealth goes down when zombies hit you
    int maxHealth = 100;
    int currentHealth = maxHealth;
    int zombieDamage = 10;

    // acid shots use the Bullet struct too, but they get their own vector so they only hurt the player
    std::vector<Bullet> acidShots;
    float acidSpeed = 500.0f;
    int acidRadius = 8;
    int acidDamage = 15;
    float acidShootInterval = 2.0f;
    float spitterRange = 350.0f; // spitters stop walking when they are this close and just shoot
    // after getting hit you can't get hit again until this timer runs out (so you don't lose all hp in one touch)
    float damageCooldown = 0.0f;
    float damageCooldownTime = 1.0f;
    bool gameOver = false;

    // all the guns you can buy, in order. you always buy the next one in the list
    std::vector<Gun> guns = {
        { "Pistol",       12, 1, 0   },
        { "Rifle",        20, 2, 20  },
        { "SMG",          35, 2, 50  },
        { "Machine Gun",  60, 3, 100 },
        { "Minigun",     120, 4, 200 }
    };
    int currentGun = 0;

    // coins and the gun you own stay when you die, everything else resets
    int coins = 0;
    std::vector<Coin> droppedCoins;
    int coinRadius = 7;

    // gameTime is how long this round has lasted, zombies get more health the bigger it gets
    float gameTime = 0.0f;
    float healthIncreaseTime = 15.0f; // every 15 seconds zombies get +1 health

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

    // health bar goes under the ammo bar and the out of ammo text
    Vector2 healthBarPosition = { 20, 65 };
    int healthBarWidth = 200;
    int healthBarHeight = 20;

    SetTargetFPS(60);
    while (!WindowShouldClose()) {
        float deltaTime = GetFrameTime();

        // when the game is over deltaTime is 0 so nothing moves, spawns or counts down anymore
        if (gameOver) deltaTime = 0.0f;

        // shop on the game over screen
        if (gameOver) {
            // B buys the next gun if there is one and you have enough coins
            if (IsKeyPressed(KEY_B) && currentGun + 1 < (int)guns.size()) {
                int nextPrice = guns[currentGun + 1].price;
                if (coins >= nextPrice) {
                    coins -= nextPrice;
                    currentGun++;
                }
            }

            // ENTER starts a new round. reset everything except coins and currentGun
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

        if (playerPosition.y < playerRadius) playerPosition.y = playerRadius;
        if (playerPosition.y > screenHeight - playerRadius) playerPosition.y = screenHeight - playerRadius;
        if (playerPosition.x < playerRadius) playerPosition.x = playerRadius;
        if (playerPosition.x > screenWidth - playerRadius) playerPosition.x = screenWidth - playerRadius;

        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && currentBullets > 0 && !gameOver) {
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

            // 1 in 4 chance the new zombie is a spitter
            bool spitter = (GetRandomValue(1, 4) == 1);

            // starts at 1 health and goes up by 1 every healthIncreaseTime seconds
            int zombieHealth = 1 + (int)(gameTime / healthIncreaseTime);

            Zombie newZombie = {
                .position = spawnPosition,
                .speed = spitter ? 120.0f : 200.0f, // spitters are slower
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

                // normal zombies always walk at you, spitters stop once they are in range
                bool shouldMove = !zombie.isSpitter || dist > spitterRange;

                if (dist > 0 && shouldMove) {
                    zombie.position.x += (dirX / dist) * zombie.speed * deltaTime;
                    zombie.position.y += (dirY / dist) * zombie.speed * deltaTime;
                }

                // spitter shooting: same direction math as when the player shoots at the mouse
                // but aimed at the player instead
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

        // move the acid shots and check if they hit the player
        for (auto& acid : acidShots) {
            if (!acid.active) continue;

            acid.position.x += acid.speed.x * deltaTime;
            acid.position.y += acid.speed.y * deltaTime;

            if (acid.position.x < 0 || acid.position.x > screenWidth ||
                acid.position.y < 0 || acid.position.y > screenHeight) {
                acid.active = false;
                continue;
            }

            float ax = acid.position.x - playerPosition.x;
            float ay = acid.position.y - playerPosition.y;
            float acidDistance = sqrtf(ax * ax + ay * ay);

            if (acidDistance < (acidRadius + playerRadius)) {
                acid.active = false;
                // uses the same damage cooldown as zombie hits so you cant get hit by everything at once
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

        // count the cooldown down every frame, same idea as spawnTimer but going down
        if (damageCooldown > 0) damageCooldown -= deltaTime;

        // zombie hits player: same distance check as bullet vs zombie
        // if the distance between centers is less than both radiuses added together they are touching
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

        // zombies dont overlap each other
        // check every pair of zombies (j starts at i + 1 so each pair is only checked once)
        // if they overlap, push both of them away from each other by half of the overlap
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

        // zombies dont overlap the player
        // this goes after the damage check so the zombie still touches you long enough to hit you
        // only the zombie gets pushed so zombies cant shove the player around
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
                    // bullets take away health now instead of killing right away
                    zombie.health -= guns[currentGun].damage;

                    if (zombie.health <= 0) {
                        zombie.alive = false;

                        // drop a coin where the zombie died, spitters are worth more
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

        // pick up coins by walking over them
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

        // same as the ammo bar math, how much of the bar is filled
        float healthPercentage = (float)currentHealth / (float)maxHealth;
        int currentHealthBarWidth = (int)(healthBarWidth * healthPercentage);

        BeginDrawing();
        ClearBackground(RAYWHITE);

        for (const auto& coin : droppedCoins) {
            if (coin.active) {
                DrawCircleV(coin.position, coinRadius, GOLD);
                DrawCircleLines(coin.position.x, coin.position.y, coinRadius, ORANGE);
            }
        }

        for (const auto& zombie : zombies) {
            if (zombie.alive) {
                // spitters are purple so you can tell them apart
                Color zombieColor = zombie.isSpitter ? PURPLE : DARKGREEN;
                DrawCircleV(zombie.position, zombie.radius, zombieColor);
                // show the zombies health in the middle of it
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
        // player flashes red while the damage cooldown is going so you can see you got hit
        Color playerColor = (damageCooldown > 0) ? RED : BLUE;
        DrawCircleV(playerPosition, playerRadius, playerColor);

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

        // coins, gun and time survived under the health bar
        DrawText(TextFormat("COINS: %d", coins), healthBarPosition.x, healthBarPosition.y + 35, 18, DARKGRAY);
        DrawText(TextFormat("GUN: %s (dmg %d)", guns[currentGun].name, guns[currentGun].damage),
                 healthBarPosition.x, healthBarPosition.y + 60, 18, DARKGRAY);
        DrawText(TextFormat("TIME: %d", (int)gameTime), healthBarPosition.x, healthBarPosition.y + 85, 18, DARKGRAY);

        if (gameOver) {
            DrawText("GAME OVER", screenWidth / 2 - MeasureText("GAME OVER", 60) / 2, screenHeight / 2 - 30, 60, RED);

            // shop text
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

    CloseWindow();
    return 0;
}
