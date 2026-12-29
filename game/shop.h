#pragma once
#include "floors.h"

const int BANDAGE_PRICE = 15, BANDAGE_HEAL = 40;
const int AMMO_PRICE = 10, AMMO_AMOUNT = 60;
const int HINT_PRICE = 40;

// The two square buttons on the right side of the screen.
const Rectangle SHOP_BUTTON = { SCREEN_W - 96.0f, 330, 76, 76 };
const Rectangle HINT_BUTTON = { SCREEN_W - 96.0f, 436, 76, 76 };
const Rectangle SHOP_PANEL = { 246, 118, 1020, 670 };
const Rectangle CLOSE_BUTTON = { SHOP_PANEL.x + SHOP_PANEL.width - 64, SHOP_PANEL.y + 20, 44, 44 };

struct ShopItem {
    const char* name;
    const char* icon;
    int price;
    int gun;        // which gun this is, 0 if it is not a gun
};

const ShopItem SHOP_ITEMS[] = {
    { "Bandage",     "icons/bandage", BANDAGE_PRICE,  0 },
    { "Ammo",        "icons/ammo",    AMMO_PRICE,     0 },
    { "Rifle",       "icons/gun1",    GUNS[1].price,  1 },
    { "SMG",         "icons/gun2",    GUNS[2].price,  2 },
    { "Machine Gun", "icons/gun3",    GUNS[3].price,  3 },
    { "Minigun",     "icons/gun4",    GUNS[4].price,  4 }
};
const int SHOP_ITEM_COUNT = 6;

inline Rectangle ItemCard(int i) {
    return { SHOP_PANEL.x + 30 + (i % 3) * 325, SHOP_PANEL.y + 100 + (i / 3) * 270.0f, 310, 255 };
}

inline void BuyItem(Game& g, int i) {
    const ShopItem& item = SHOP_ITEMS[i];
    if (item.gun > 0 && g.ownsGun[item.gun]) {
        g.gun = item.gun;
        Say(g, TextFormat("%s equipped", item.name), 2);
        return;
    }
    if (g.coins < item.price) {
        Say(g, TextFormat("You need %d more coins", item.price - g.coins), 2);
        return;
    }
    g.coins -= item.price;
    if (item.gun > 0) {
        g.ownsGun[item.gun] = true;
        g.gun = item.gun;
        g.loaded[item.gun] = GUNS[item.gun].magazineSize;
        g.spareAmmo += GUNS[item.gun].magazineSize;
    }
    else if (i == 0) g.bandages++;
    else             g.spareAmmo += AMMO_AMOUNT;
    Say(g, TextFormat("Bought: %s", item.name), 2);
}

// The game is paused while this runs.
inline void UpdateShop(Game& g, const Input& in) {
    if (in.shop || in.back) g.shopOpen = false;
    if (!in.firePressed) return;
    if (CheckCollisionPointRec(in.mouse, CLOSE_BUTTON) || !CheckCollisionPointRec(in.mouse, SHOP_PANEL)) g.shopOpen = false;
    for (int i = 0; i < SHOP_ITEM_COUNT; i++) {
        if (CheckCollisionPointRec(in.mouse, ItemCard(i))) BuyItem(g, i);
    }
}

inline void UseBandage(Game& g) {
    if (g.bandages == 0) Say(g, "No bandages. Buy some in the shop (B)", 2);
    else if (g.health >= g.maxHealth) Say(g, "You are already at full health", 2);
    else {
        g.bandages--;
        g.health = std::min(g.health + BANDAGE_HEAL, g.maxHealth);
    }
}

inline void BuyHint(Game& g) {
    Say(g, "There is no puzzle here", 2);
}

inline void DrawIcon(const char* name, Rectangle box, float scale) {
    Texture2D& art = Art(name);
    float w = art.width * scale, h = art.height * scale;
    DrawTextureEx(art, { floorf(box.x + (box.width - w) / 2), floorf(box.y + (box.height - h) / 2) }, 0, scale, WHITE);
}

inline void DrawPanel(Rectangle box, Color color, Color edge) {
    DrawRectangleRounded(box, 28 / std::min(box.width, box.height), 6, edge);
    DrawRectangleRounded({ box.x + 4, box.y + 4, box.width - 8, box.height - 8 }, 22 / std::min(box.width, box.height), 6, color);
}

const Color PANEL = { 44, 46, 66, 255 }, PANEL_EDGE = { 20, 20, 30, 255 }, CARD = { 64, 68, 94, 255 }, CARD_HOVER = { 84, 90, 124, 255 };

inline void DrawLabel(const char* text, Rectangle button, Color color) {
    int width = MeasureText(text, 14), x = button.x + button.width / 2 - width / 2, y = button.y + button.height + 5;
    DrawRectangle(x - 5, y - 2, width + 10, 18, Fade(BLACK, 0.65f));
    DrawText(text, x, y, 14, color);
}

inline void DrawSideButtons(const Game& g, Vector2 mouse) {
    for (const Rectangle& button : { SHOP_BUTTON, HINT_BUTTON }) {
        bool hover = CheckCollisionPointRec(mouse, button);
        DrawPanel(button, hover ? CARD_HOVER : CARD, PANEL_EDGE);
    }
    DrawIcon("icons/cart", SHOP_BUTTON, 2);
    DrawIcon("icons/bulb", HINT_BUTTON, 2);
    DrawLabel("SHOP (B)", SHOP_BUTTON, WHITE);
    DrawLabel(TextFormat("HINT (H) %d", HINT_PRICE), HINT_BUTTON, g.coins >= HINT_PRICE ? GOLD : LIGHTGRAY);
}

inline void DrawShop(const Game& g, Vector2 mouse) {
    DrawRectangle(0, 0, SCREEN_W, SCREEN_H, Fade(BLACK, 0.55f));
    DrawPanel(SHOP_PANEL, PANEL, PANEL_EDGE);
    DrawText("SHOP", SHOP_PANEL.x + 34, SHOP_PANEL.y + 28, 44, WHITE);
    DrawText(TextFormat("COINS: %d", g.coins), SHOP_PANEL.x + 200, SHOP_PANEL.y + 40, 26, GOLD);
    DrawPanel(CLOSE_BUTTON, CheckCollisionPointRec(mouse, CLOSE_BUTTON) ? RED : Color{ 170, 60, 60, 255 }, PANEL_EDGE);
    DrawText("X", CLOSE_BUTTON.x + 14, CLOSE_BUTTON.y + 10, 26, WHITE);

    for (int i = 0; i < SHOP_ITEM_COUNT; i++) {
        const ShopItem& item = SHOP_ITEMS[i];
        Rectangle card = ItemCard(i);
        DrawPanel(card, CheckCollisionPointRec(mouse, card) ? CARD_HOVER : CARD, PANEL_EDGE);
        DrawIcon(item.icon, { card.x, card.y + 14, card.width, 100 }, 3);
        DrawText(item.name, card.x + card.width / 2 - MeasureText(item.name, 26) / 2, card.y + 124, 26, WHITE);
        const char* about = i == 0 ? TextFormat("Heals %d. You have %d", BANDAGE_HEAL, g.bandages)
                          : i == 1 ? TextFormat("+%d bullets. You have %d", AMMO_AMOUNT, g.spareAmmo)
                                   : TextFormat("Damage %d  Ammo %d%s", GUNS[item.gun].damage, GUNS[item.gun].magazineSize, GUNS[item.gun].automatic ? "  Auto" : "");
        DrawText(about, card.x + card.width / 2 - MeasureText(about, 18) / 2, card.y + 158, 18, LIGHTGRAY);

        bool owned = item.gun > 0 && g.ownsGun[item.gun];
        const char* price = owned ? (g.gun == item.gun ? "EQUIPPED" : "EQUIP") : TextFormat("%d COINS", item.price);
        Color color = owned ? Color{ 70, 130, 180, 255 } : g.coins >= item.price ? Color{ 70, 150, 70, 255 } : Color{ 110, 70, 70, 255 };
        DrawRectangleRounded({ card.x + 50, card.y + 194, card.width - 100, 42 }, 0.3f, 4, color);
        DrawText(price, card.x + card.width / 2 - MeasureText(price, 22) / 2, card.y + 204, 22, WHITE);
    }
}
