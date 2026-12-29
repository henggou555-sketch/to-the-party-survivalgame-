#pragma once
#include "assets.h"
#include "movement.h"
#include "raymath.h"

const float ACID_SPEED = 400.0f;
const float SPITTER_RANGE = 350.0f;
const float ACID_SHOOT_INTERVAL = 2.0f;

inline Zombie MakeZombie(ZombieType type, Vector2 position, int health, float speed) {
    Zombie zombie = {};
    zombie.position = position;
    zombie.speed = speed;
    zombie.radius = type == BOSS ? 34 : 16;
    zombie.alive = true;
    zombie.awake = true;
    zombie.type = type;
    zombie.health = zombie.maxHealth = health;
    return zombie;
}

inline void HurtPlayer(Game& g, int damage) {
    if (g.damageCooldown > 0 || g.gameOver) return;
    g.health -= damage;
    g.damageCooldown = 1.0f;
    Play("hurt");
    if (g.health <= 0) {
        g.health = 0;
        g.gameOver = true;
        Play("gameover");
    }
}

inline void Shoot(Game& g, const Input& in) {
    const Gun& gun = GUNS[g.gun];
    bool wantsToShoot = in.firePressed || (gun.automatic && in.fireDown);
    if (!wantsToShoot || g.fireTimer > 0 || g.loaded[g.gun] <= 0) return;
    Vector2 aim = GetScreenToWorld2D(in.mouse, g.camera);
    float dx = aim.x - g.player.x, dy = aim.y - (g.player.y - BODY_HEIGHT);
    float distance = sqrtf(dx * dx + dy * dy);
    if (distance == 0) return;
    g.bullets.push_back({ g.player, { dx / distance * 2000, dy / distance * 2000 }, gun.damage, true });
    g.loaded[g.gun]--;
    g.fireTimer = gun.fireDelay;
    PlayGunSound();
}

inline void Reload(Game& g) {
    int room = GUNS[g.gun].magazineSize - g.loaded[g.gun];
    if (room > 0) Play("reload");
    if (g.gun == 0) g.loaded[0] += room;    // the pistol never runs out
    else {
        int bullets = std::min(room, g.spareAmmo);
        g.loaded[g.gun] += bullets;
        g.spareAmmo -= bullets;
        if (g.loaded[g.gun] == 0) Say(g, "No ammo left! Press 1 for your pistol or B for the shop", 3);
    }
}

inline void KillZombie(Game& g, Zombie& zombie) {
    zombie.alive = false;
    g.kills++;
    Play("die");
    g.droppedCoins.push_back({ zombie.position, zombie.type == NORMAL ? 1 : zombie.type == SPITTER ? 3 : 60, 0, true });
    if (GetRandomValue(1, 5) == 1) g.droppedCoins.push_back({ { zombie.position.x + 26, zombie.position.y + 4 }, 0, 12, true });
}

inline void UpdateZombies(Game& g, float dt) {
    for (Zombie& zombie : g.zombies) {
        float distance = Distance(zombie.position, g.player);
        if (g.floor == 0 && distance > 2000) {
            zombie.alive = false;
            continue;
        }
        if (zombie.hurtTimer > 0) {
            zombie.hurtTimer -= dt;
            zombie.awake = true;
        }
        if (!zombie.awake) {
            // wake up when the player is close or can be seen
            if (distance > 480 || (distance > 170 && !ClearLine(g, zombie.position, g.player, 2))) continue;
            zombie.awake = true;
            Play(zombie.type == BOSS ? "roar" : "groan1");
        }
        zombie.groanTimer -= dt;
        if (zombie.groanTimer <= 0) {
            if (zombie.groanTimer > -1 && distance < 700) Play(zombie.type == BOSS ? "roar" : GetRandomValue(0, 1) ? "groan1" : "groan2");
            zombie.groanTimer = GetRandomValue(50, 140) / 10.0f;
        }

        bool canSpit = zombie.type != NORMAL && distance < SPITTER_RANGE && ClearLine(g, zombie.position, g.player, 4);
        bool walking = !(zombie.type == SPITTER && canSpit) && distance > g.playerRadius + zombie.radius;
        Vector2 way = WayToPlayer(g, zombie.position, std::min(zombie.radius, 20));
        if (walking) {
            zombie.position.x += way.x * zombie.speed * dt;
            zombie.position.y += way.y * zombie.speed * dt;
            zombie.walkTimer += dt;
        }
        else {
            zombie.walkTimer = 0;
        }
        if (fabsf(way.x) > fabsf(way.y)) zombie.facing = way.x < 0 ? 2 : 3;
        else                             zombie.facing = way.y < 0 ? 1 : 0;

        if (canSpit) {
            zombie.shootTimer += dt;
            if (zombie.shootTimer >= ACID_SHOOT_INTERVAL && distance > 0) {
                zombie.shootTimer = 0;
                Play("spit");
                Vector2 aim = { (g.player.x - zombie.position.x) / distance, (g.player.y - zombie.position.y) / distance };
                g.acid.push_back({ zombie.position, { aim.x * ACID_SPEED, aim.y * ACID_SPEED }, 15, true });
                if (zombie.type == BOSS) {
                    // the boss spits three at once
                    for (float turn : { -0.35f, 0.35f }) {
                        Vector2 side = Vector2Rotate(aim, turn);
                        g.acid.push_back({ zombie.position, { side.x * ACID_SPEED, side.y * ACID_SPEED }, 15, true });
                    }
                }
            }
        }
        if (distance < g.playerRadius + zombie.radius + 6) HurtPlayer(g, zombie.type == BOSS ? 25 : 10);
    }

    // zombies push each other apart instead of stacking up
    for (size_t i = 0; i < g.zombies.size(); i++) {
        for (size_t j = i + 1; j < g.zombies.size(); j++) {
            Zombie& a = g.zombies[i];
            Zombie& b = g.zombies[j];
            float distance = Distance(a.position, b.position), apart = a.radius + b.radius;
            if (distance >= apart || distance <= 0) continue;
            float pushX = (b.position.x - a.position.x) / distance * (apart - distance) / 2;
            float pushY = (b.position.y - a.position.y) / distance * (apart - distance) / 2;
            a.position.x -= pushX;
            a.position.y -= pushY;
            b.position.x += pushX;
            b.position.y += pushY;
        }
    }
    for (Zombie& zombie : g.zombies) {
        // and they cannot stand on top of the player
        float distance = Distance(zombie.position, g.player), apart = zombie.radius + g.playerRadius;
        if (distance < apart && distance > 0) {
            zombie.position.x = g.player.x + (zombie.position.x - g.player.x) / distance * apart;
            zombie.position.y = g.player.y + (zombie.position.y - g.player.y) / distance * apart;
        }
        StayOutOfSolids(g, zombie.position, std::min(zombie.radius, 20));
    }
}

inline void UpdateBullets(Game& g, float dt) {
    // bullets are fast, so move them in small steps to never skip over anything
    const int steps = 4;
    for (Bullet& bullet : g.bullets) {
        for (int i = 0; i < steps && bullet.active; i++) {
            bullet.position.x += bullet.speed.x * dt / steps;
            bullet.position.y += bullet.speed.y * dt / steps;
            if (InsideSolid(g, bullet.position) || Distance(bullet.position, g.player) > 1500) bullet.active = false;
            for (Zombie& zombie : g.zombies) {
                if (!bullet.active) break;
                if (!zombie.alive || Distance(bullet.position, zombie.position) > zombie.radius + 12) continue;
                bullet.active = false;
                zombie.health -= bullet.damage;
                zombie.hurtTimer = 0.1f;
                Play("hit");
                if (zombie.health <= 0) KillZombie(g, zombie);
            }
        }
    }
    for (Bullet& acid : g.acid) {
        acid.position.x += acid.speed.x * dt;
        acid.position.y += acid.speed.y * dt;
        if (InsideSolid(g, acid.position) || Distance(acid.position, g.player) > 1500) acid.active = false;
        else if (Distance(acid.position, g.player) < g.playerRadius + 8) {
            acid.active = false;
            HurtPlayer(g, acid.damage);
        }
    }
}

inline void PickUpCoins(Game& g) {
    for (Coin& coin : g.droppedCoins) {
        if (Distance(coin.position, g.player) < g.playerRadius + 24) {
            g.coins += coin.value;
            g.spareAmmo += coin.ammo;
            coin.active = false;
            Play("coin");
        }
    }
}

template <typename T, typename Check>
void RemoveWhere(std::vector<T>& list, Check gone) {
    list.erase(std::remove_if(list.begin(), list.end(), gone), list.end());
}

inline void CleanUp(Game& g) {
    RemoveWhere(g.bullets, [](const Bullet& b) { return !b.active; });
    RemoveWhere(g.acid, [](const Bullet& b) { return !b.active; });
    RemoveWhere(g.droppedCoins, [](const Coin& c) { return !c.active; });
    RemoveWhere(g.zombies, [](const Zombie& z) { return !z.alive; });
}

inline void DrawShadow(Vector2 position, float width) {
    DrawEllipse(position.x, position.y + 8, width, width * 0.38f, Fade(BLACK, 0.25f));
}

inline void DrawZombie(const Zombie& zombie) {
    const char* names[] = { "zombie", "spitter", "boss" };
    const char* ways[] = { "down", "up", "left", "right" };
    int step = zombie.walkTimer > 0 ? 1 + (int)(zombie.walkTimer / 0.2f) % 2 : 0;
    DrawShadow(zombie.position, zombie.radius * 1.4f);
    float feet = zombie.type == BOSS ? 30 : 22;     // empty space under the feet in the picture
    DrawArt(TextFormat("%s/%s%d", names[zombie.type], ways[zombie.facing], step), zombie.position.x, zombie.position.y + feet,
            zombie.hurtTimer > 0 ? Color{ 255, 120, 120, 255 } : WHITE);
    if (zombie.health < zombie.maxHealth && zombie.type != BOSS) {
        DrawRectangle(zombie.position.x - 22, zombie.position.y - 84, 44, 6, BLACK);
        DrawRectangle(zombie.position.x - 21, zombie.position.y - 83, 42 * zombie.health / zombie.maxHealth, 4, RED);
    }
}

inline void DrawPlayer(const Game& g) {
    DrawShadow(g.player, 24);
    DrawTextureV(playerSprites[g.facing][g.frame], { floorf(g.player.x - 48), floorf(g.player.y - 78) },
                 g.damageCooldown > 0 ? Color{ 255, 110, 110, 255 } : WHITE);
}

inline void DrawCoin(const Coin& coin, float time) {
    float x = coin.position.x, y = coin.position.y + sinf(time * 5 + x) * 3;
    if (coin.ammo > 0) {
        DrawArt("icons/ammo", x, y + 20);
        return;
    }
    int size = coin.value > 1 ? 12 : 9;
    DrawCircle(x, y, size + 2, { 90, 56, 16, 255 });
    DrawCircle(x, y, size, GOLD);
    DrawRectangle(x - 2, y - size / 2, 4, size, { 200, 140, 20, 255 });
}
