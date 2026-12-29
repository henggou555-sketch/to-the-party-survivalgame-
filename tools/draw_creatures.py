# Draws the zombies, the boss and the family.  Run: python3 tools/draw_creatures.py
from pixel import Canvas, INK, shade

ZOMBIE = dict(skin="#6fa05f", hair="#2f3326", shirt="#75593c", pants="#2f2c33", eye="#f1ecc4", mouth="#7d1f24")
SPITTER = dict(skin="#a3b23f", hair="#4b2a55", shirt="#6a3d7c", pants="#332a40", eye="#ffef7a", mouth="#c9ff3b")
BOSS = dict(skin="#5d8a63", hair="#23231f", shirt="#2c3148", pants="#20222f", eye="#ff5a3c", mouth="#8d1b1f")


def creature(way, step, c, size=1.0, boss=False):
    """way: down, up, left or right.  step: 0 standing, 1 and 2 walking."""
    if way == "left":
        return creature("right", step, c, size, boss).flipped()

    side = int(48 * size)
    art = Canvas(side, side, seed=7)
    skin, dark = c["skin"], shade(c["skin"], 0.74)
    shirt, shirt_dark = c["shirt"], shade(c["shirt"], 0.72)

    def r(x, y, w, h, color):
        x0, y0 = round(x * size), round(y * size)
        art.rect(x0, y0, max(1, round((x + w) * size) - x0), max(1, round((y + h) * size) - y0), color)

    bob = 1 if step else 0
    if way == "right":
        front, back = (4, -3) if step == 1 else (-3, 4) if step == 2 else (0, 0)
        r(20 + back, 36, 5, 6, shade(c["pants"], 0.7))
        r(20 + back, 41, 6, 2, dark)
        r(22 + front, 36, 5, 6, c["pants"])
        r(22 + front, 41, 6, 2, skin)
        r(17, 25 + bob, 12, 12, shirt)
        r(17, 25 + bob, 3, 12, shirt_dark)
        r(24, 34 + bob, 2, 3, skin)
        r(26, 26 + bob, 11, 3, dark)
        r(22, 28 + bob, 5, 4, shirt_dark)
        r(26, 29 + bob, 12, 3, skin)
        r(37, 28 + bob, 2, 2, skin)
        r(15, 8 + bob, 17, 17, skin)
        r(15, 8 + bob, 7, 14, c["hair"])
        r(15, 6 + bob, 16, 5, c["hair"])
        r(18, 4 + bob, 3, 3, c["hair"])
        r(26, 5 + bob, 3, 2, c["hair"])
        r(19, 16 + bob, 3, 4, dark)
        r(26, 14 + bob, 4, 4, c["eye"])
        r(28, 15 + bob, 2, 2, INK)
        r(32, 17 + bob, 1, 3, skin)
        r(26, 21 + bob, 6, 3, c["mouth"])
        r(28, 21 + bob, 1, 1, "#f4efdc")
        r(17, 22 + bob, 6, 3, dark)
    else:
        left, right = (-3, 2) if step == 1 else (2, -3) if step == 2 else (0, 0)
        r(17, 36, 5, 6 + left // 2, c["pants"])
        r(26, 36, 5, 6 + right // 2, c["pants"])
        r(16, 41 + left // 2, 6, 2, skin)
        r(26, 41 + right // 2, 6, 2, skin)
        r(16, 25 + bob, 16, 12, shirt)
        r(16, 34 + bob, 16, 2, shirt_dark)
        r(20, 34 + bob, 3, 3, skin)
        r(27, 35 + bob, 2, 2, c["pants"])
        if way == "down":
            r(11, 26 + bob, 5, 8 + left, shirt_dark)
            r(32, 26 + bob, 5, 8 + right, shirt_dark)
            r(10, 32 + bob + left, 6, 5, skin)
            r(32, 32 + bob + right, 6, 5, skin)
            r(22, 25 + bob, 4, 3, skin)
        else:
            r(10, 19 + left + bob, 4, 9, skin)
            r(34, 19 + right + bob, 4, 9, skin)
            r(12, 26 + bob, 4, 5, shirt_dark)
            r(32, 26 + bob, 4, 5, shirt_dark)
            r(23, 27 + bob, 2, 6, shirt_dark)
        r(14, 8 + bob, 20, 17, skin)
        r(13, 15 + bob, 1, 4, dark)
        r(34, 15 + bob, 1, 4, dark)
        r(14, 6 + bob, 20, 5, c["hair"])
        r(16, 4 + bob, 4, 3, c["hair"])
        r(25, 4 + bob, 3, 3, c["hair"])
        r(31, 5 + bob, 2, 3, c["hair"])
        if way == "up":
            r(14, 8 + bob, 20, 14, c["hair"])
            r(18, 13 + bob, 4, 2, shade(c["hair"], 1.5))
            r(27, 17 + bob, 3, 2, dark)
        else:
            r(14, 10 + bob, 3, 4, c["hair"])
            r(31, 10 + bob, 3, 3, c["hair"])
            r(17, 14 + bob, 5, 4, c["eye"])
            r(26, 14 + bob, 5, 4, c["eye"])
            r(19, 15 + bob, 2, 2, INK)
            r(27, 15 + bob, 2, 2, INK)
            r(17, 18 + bob, 5, 1, dark)
            r(26, 18 + bob, 5, 1, dark)
            r(20, 20 + bob, 9, 3, c["mouth"])
            r(21, 20 + bob, 1, 1, "#f4efdc")
            r(26, 20 + bob, 1, 1, "#f4efdc")
            r(30, 11 + bob, 2, 2, "#8d2f2c")
    if boss and way == "down":
        r(21, 25 + bob, 6, 6, "#d9d4c5")
        r(23, 26 + bob, 2, 8, "#a02a2a")
    if boss and way == "right":
        r(26, 25 + bob, 3, 6, "#d9d4c5")
        r(27, 26 + bob, 1, 8, "#a02a2a")
    art.speckle(0, int(25 * size), side, int(12 * size), [shade(shirt, 0.6), "#5b2523"], 0.035)
    art.outline()
    return art


def person(hair, top, bottom, skin="#efc09a", long_hair=False, old=False, kid=False, hat=None):
    art = Canvas(48, 48)
    drop = 6 if kid else 0
    skin_dark = shade(skin, 0.84)
    if long_hair:
        art.rect(13, 12 + drop, 22, 18, shade(hair, 0.8))
    art.rect(17, 36, 6, 7, bottom)
    art.rect(25, 36, 6, 7, bottom)
    art.rect(16, 42, 7, 2, INK)
    art.rect(25, 42, 7, 2, INK)
    art.rect(16, 25 + drop, 16, 13 - drop, top)
    art.rect(16, 36, 16, 2, shade(bottom, 1.15))
    art.rect(12, 26 + drop, 4, 8 - drop // 2, shade(top, 0.8))
    art.rect(32, 26 + drop, 4, 8 - drop // 2, shade(top, 0.8))
    art.rect(12, 33 + drop // 2, 4, 3, skin)
    art.rect(32, 33 + drop // 2, 4, 3, skin)
    art.rect(14, 8 + drop, 20, 17, skin)
    art.rect(14, 23 + drop, 20, 2, skin_dark)
    art.rect(14, 6 + drop, 20, 6, hair)
    art.rect(16, 5 + drop, 14, 2, shade(hair, 1.2))
    art.rect(13, 9 + drop, 3, 8, hair)
    art.rect(32, 9 + drop, 3, 8, hair)
    art.rect(17, 12 + drop, 5, 2, hair)
    art.rect(18, 15 + drop, 3, 4, INK)
    art.rect(27, 15 + drop, 3, 4, INK)
    art.dot(18, 15 + drop, "#ffffff")
    art.dot(27, 15 + drop, "#ffffff")
    art.rect(16, 19 + drop, 2, 1, "#e58f86")
    art.rect(30, 19 + drop, 2, 1, "#e58f86")
    art.rect(22, 21 + drop, 5, 1, "#8e3b3b")
    if old:
        art.rect(17, 14 + drop, 5, 1, "#dfe6ee")
        art.rect(26, 14 + drop, 5, 1, "#dfe6ee")
        art.rect(22, 16 + drop, 4, 1, "#dfe6ee")
    if hat:
        for i in range(8):
            art.rect(23 - i // 2, i - 2 + drop, 2 + 2 * (i // 2), 1, hat if i % 3 else "#ffe27a")
    art.outline()
    return art


if __name__ == "__main__":
    for name, colors, size, boss in (("zombie", ZOMBIE, 1, False), ("spitter", SPITTER, 1, False), ("boss", BOSS, 1.9, True)):
        for way in ("down", "up", "left", "right"):
            for step in range(3):
                creature(way, step, colors, size, boss).save(f"{name}/{way}{step}")

    person("#6b4226", "#c0504d", "#3a4a6b", long_hair=True, hat="#4fb0c6").save("family/mom")
    person("#3a2a20", "#3d7a5a", "#4a4038", hat="#e0803a").save("family/dad")
    person("#d9d9de", "#8a6fb0", "#5a4a6b", long_hair=True, old=True).save("family/grandma")
    person("#c9c9cf", "#5b7a94", "#494d5c", old=True, hat="#d14d6a").save("family/grandpa")
    person("#6b4226", "#e8c04a", "#3a6ba0", kid=True, long_hair=True, hat="#d14d9a").save("family/sister")
    person("#2a2430", "#4a90c0", "#40363a", kid=True, hat="#63b04a").save("family/brother")
    person("#a0522d", "#5ab0a0", "#6b3a4a", long_hair=True, skin="#d9a27a").save("family/aunt")
    person("#1f1b22", "#d08a3a", "#33405a", skin="#a8714a").save("family/uncle")
