# Draws everything inside the office.  Run: python3 tools/draw_inside.py
import math

from pixel import Canvas, INK, shade

WOOD, WOOD_DARK, CREAM = "#a8683f", "#6e3f2c", "#e8d3a4"
METAL, METAL_DARK = "#8b95a8", "#525b70"
BOOKS = ("#b8453f", "#3f7fb0", "#4f9a56", "#d9a441", "#7a5aa0", "#d8d2c4")


def legs(art, x, y, w, h, color):
    art.rect(x, y, 3, h, color)
    art.rect(x + w - 3, y, 3, h, color)
    art.rect(x + 3, y, w - 6, h - 4, shade(color, 0.45))


def mug(art, x, y, color="#c8453d"):
    art.rect(x, y, 5, 6, color)
    art.rect(x + 5, y + 1, 2, 3, shade(color, 0.7))
    art.rect(x, y, 5, 1, "#3a2420")


def monitor(art, x, y, on=True):
    art.block(x, y, 24, 17, "#c5ccd8")
    art.rect(x + 2, y + 2, 20, 12, "#252c44")
    if on:
        for i in range(4):
            art.rect(x + 4, y + 4 + i * 2, art.rng.randrange(4, 14), 1, ("#6fcf7a", "#b05ab0")[i % 2])
    else:
        art.line(x + 6, y + 4, x + 14, y + 12, "#a9c8d8")
        art.line(x + 14, y + 4, x + 10, y + 13, "#a9c8d8")
    art.rect(x + 10, y + 17, 4, 3, "#2a2a38")
    art.rect(x + 6, y + 20, 12, 2, "#2a2a38")


def desk(on=True, top=CREAM):
    art = Canvas(52, 46, 2 if on else 5)
    legs(art, 3, 34, 46, 11, WOOD_DARK)
    art.block(1, 22, 50, 12, top)
    art.rect(2, 33, 48, 4, WOOD)
    monitor(art, 12, 2, on)
    art.rect(14, 26, 20, 5, "#aab3c4")
    for i in range(9):
        art.rect(15 + i * 2, 27 + i % 2, 1, 2, "#5d667a")
    art.rect(37, 27, 4, 4, "#d5dbe6")
    mug(art, 43, 23)
    art.rect(4, 25, 7, 6, "#f4f1e6")
    art.rect(5, 27, 5, 1, "#8a8f9c")
    art.outline()
    return art


def chair():
    art = Canvas(24, 32)
    art.rect(5, 3, 14, 15, "#5a6786")
    art.rect(7, 5, 10, 3, "#7583a4")
    art.rect(3, 14, 18, 8, "#4a5570")
    art.rect(10, 22, 4, 4, "#2a2a38")
    art.rect(5, 26, 14, 2, "#2a2a38")
    art.rect(4, 28, 3, 2, "#2a2a38")
    art.rect(17, 28, 3, 2, "#2a2a38")
    art.outline()
    return art


def reception():
    art = Canvas(110, 46, 3)
    art.block(1, 12, 108, 10, "#c98d58")
    art.rect(2, 22, 106, 22, WOOD)
    for x in range(6, 104, 14):
        art.box(x, 25, 12, 15, shade(WOOD, 0.86), WOOD_DARK)
    monitor(art, 12, 0)
    art.rect(50, 8, 10, 8, "#f4f1e6")
    art.rect(52, 10, 6, 1, "#8a8f9c")
    art.ellipse(78, 13, 4, 3, "#d9b13c")
    art.rect(76, 9, 4, 2, "#f4d873")
    mug(art, 94, 10, "#4a90c0")
    art.outline()
    return art


def bookshelf(seed, messy=False):
    art = Canvas(44, 66, seed)
    art.block(1, 1, 42, 64, WOOD)
    art.rect(2, 2, 40, 5, "#d59a62")
    for row in range(4):
        y = 9 + row * 14
        art.rect(4, y, 36, 11, "#3a2420")
        x = 5
        while x < 37:
            w, h = art.rng.randrange(2, 5), art.rng.randrange(7, 11)
            if not (messy and art.rng.random() < 0.4):
                color = art.rng.choice(BOOKS)
                art.rect(x, y + 11 - h, w, h, color)
                art.rect(x, y + 13 - h, w, 1, shade(color, 1.35))
            x += w
        art.rect(4, y + 11, 36, 2, "#8a5534")
    art.outline()
    return art


def cabinet():
    art = Canvas(26, 48)
    art.block(1, 1, 24, 46, METAL)
    for i in range(3):
        art.box(3, 8 + i * 12, 20, 11, "#a4adbe", METAL_DARK)
        art.rect(10, 12 + i * 12, 6, 2, "#2f3545")
    return art


def copier():
    art = Canvas(40, 44)
    art.block(2, 12, 36, 30, "#cfd6e2")
    art.block(1, 4, 38, 10, "#e6ebf2")
    art.rect(5, 6, 20, 4, "#6d7a90")
    art.rect(29, 7, 6, 4, "#59c27a")
    art.rect(6, 20, 26, 3, "#2f3545")
    art.rect(8, 21, 22, 6, "#fbfaf3")
    art.rect(5, 32, 28, 1, "#8b95a8")
    art.outline()
    return art


def boxes():
    art = Canvas(44, 42)
    for x, y in ((2, 20), (22, 22), (11, 3)):
        art.block(x, y, 20, 18, "#c48a55")
        art.rect(x + 1, y + 1, 18, 5, "#dca76f")
        art.rect(x + 8, y + 1, 4, 16, "#ead2a2")
    art.outline()
    return art


def cooler():
    art = Canvas(24, 56)
    art.rect(5, 2, 14, 17, "#7fc3e0")
    art.rect(7, 4, 3, 12, "#c7ecf7")
    art.rect(5, 12, 14, 2, "#4f97ba")
    art.block(3, 19, 18, 35, "#d5dbe6")
    art.rect(6, 24, 12, 10, "#5d667a")
    art.rect(7, 25, 3, 3, "#e2483d")
    art.rect(14, 25, 3, 3, "#4a90e0")
    art.outline()
    return art


def plant(seed=1):
    art = Canvas(34, 56, seed)
    art.rect(16, 18, 2, 24, "#5a7a3a")
    for a in range(11):
        angle = math.pi + a * math.pi / 10
        for i in range(15):
            x = 17 + math.cos(angle) * i
            y = 24 + math.sin(angle) * i * 1.25 + (i * i) * 0.045
            art.rect(x, y, 3, 2, ("#4f9a46", "#3c7d3a", "#6cb85a")[a % 3])
    art.rect(9, 40, 16, 4, "#b56a45")
    art.rect(10, 44, 14, 9, "#94512f")
    art.rect(20, 44, 4, 9, "#743c22")
    art.outline()
    return art


def trash():
    art = Canvas(22, 28, 2)
    art.rect(4, 4, 6, 6, "#f4f1e6")
    art.rect(10, 2, 7, 7, "#e2ddcd")
    art.rect(3, 9, 16, 16, "#6d7a94")
    art.rect(2, 8, 18, 3, "#8b98b4")
    for y in range(12, 24, 2):
        for x in range(4 + y // 2 % 2, 18, 2):
            art.dot(x, y, "#4c566c")
    art.outline()
    return art


def sofa(color="#e09a35"):
    art = Canvas(66, 40)
    art.block(3, 3, 60, 18, color)
    art.block(1, 12, 9, 25, shade(color, 0.86))
    art.block(56, 12, 9, 25, shade(color, 0.86))
    art.block(9, 19, 24, 12, shade(color, 1.1))
    art.block(33, 19, 24, 12, shade(color, 1.1))
    art.rect(9, 31, 48, 5, shade(color, 0.7))
    art.outline()
    return art


def low_table():
    art = Canvas(56, 30, 3)
    legs(art, 4, 18, 48, 11, "#8a5a2c")
    art.block(1, 6, 54, 14, "#e0b25a")
    art.rect(10, 9, 12, 7, "#5cb86a")
    art.ellipse(38, 12, 9, 4, "#d9d4c5")
    art.rect(33, 8, 9, 5, "#fbfaf3")
    art.outline()
    return art


def meeting_table():
    art = Canvas(110, 56, 8)
    legs(art, 6, 38, 98, 16, WOOD_DARK)
    art.block(1, 10, 108, 30, "#9a5f3f")
    art.rect(2, 40, 106, 3, WOOD_DARK)
    for x, y in ((12, 15), (36, 26), (62, 14), (84, 25)):
        art.rect(x, y, 13, 9, "#f4f1e6")
        art.rect(x + 2, y + 2, 9, 1, "#8a8f9c")
        art.rect(x + 2, y + 5, 6, 1, "#8a8f9c")
    mug(art, 54, 20, "#4a90c0")
    mug(art, 28, 15)
    art.outline()
    return art


def fridge():
    art = Canvas(36, 70)
    art.block(1, 1, 34, 68, "#a9d5e6")
    art.rect(2, 26, 32, 2, "#4d7f96")
    art.rect(5, 12, 3, 10, "#5b6a7a")
    art.rect(5, 33, 3, 16, "#5b6a7a")
    art.rect(20, 7, 8, 7, "#f4e28a")
    art.rect(17, 34, 7, 8, "#f4f1e6")
    art.rect(26, 32, 4, 4, "#e2483d")
    art.outline()
    return art


def counter_base(w, top="#cfc9e0"):
    art = Canvas(w, 46, 4)
    art.block(1, 8, w - 2, 14, top)
    art.rect(2, 22, w - 4, 22, "#8a4f38")
    for x in range(4, w - 14, 18):
        art.box(x, 25, 16, 16, "#a3624a", "#5a3024")
        art.rect(x + 12, 31, 2, 4, "#e0c070")
    return art


def counter():
    art = counter_base(44)
    art.rect(8, 11, 14, 7, "#c98d58")
    art.rect(20, 13, 4, 2, "#c98d58")
    art.rect(30, 6, 7, 10, "#7fa8c0")
    art.rect(30, 6, 7, 2, "#c7ecf7")
    art.outline()
    return art


def sink():
    art = counter_base(44)
    art.box(8, 10, 26, 10, "#6d9db8", "#4c566c")
    art.rect(10, 12, 22, 3, "#4d7f96")
    art.rect(20, 2, 3, 9, "#d5dbe6")
    art.rect(20, 2, 8, 2, "#d5dbe6")
    art.outline()
    return art


def stove():
    art = Canvas(44, 50, 1)
    art.block(1, 10, 42, 14, "#3a3d4c")
    art.rect(2, 24, 40, 24, "#5b6274")
    art.box(7, 30, 30, 14, "#e08a3a", "#1b1a26")
    art.rect(9, 32, 26, 4, "#f6c35a")
    for x in (6, 14, 28, 36):
        art.rect(x, 25, 3, 3, "#d5dbe6")
    art.ellipse(13, 16, 8, 4, "#1b1a26")
    art.ellipse(13, 15, 5, 2, "#fbfaf3")
    art.rect(12, 14, 3, 2, "#f2c14e")
    art.rect(25, 3, 14, 13, "#b9c2d2")
    art.rect(25, 3, 14, 2, "#e6ebf2")
    art.outline()
    return art


def island():
    art = counter_base(80)
    art.ellipse(18, 13, 9, 4, "#a8683f")
    art.ellipse(18, 11, 7, 4, "#5cb86a")
    art.rect(44, 10, 20, 8, "#d59a62")
    art.rect(48, 12, 8, 2, "#d5dbe6")
    art.rect(56, 12, 4, 2, "#3a2420")
    art.outline()
    return art


def wall_cupboard():
    art = Canvas(48, 26)
    art.block(1, 1, 46, 24, WOOD)
    art.box(4, 4, 19, 18, "#bd7a4c", WOOD_DARK)
    art.box(25, 4, 19, 18, "#bd7a4c", WOOD_DARK)
    art.rect(19, 12, 2, 4, "#e0c070")
    art.rect(27, 12, 2, 4, "#e0c070")
    return art


def hood():
    art = Canvas(48, 28)
    for i in range(16):
        art.rect(14 - i * 0.8, 1 + i, 20 + i * 1.6, 1, shade("#a9d5e6", 1.05 - i * 0.012))
    art.rect(1, 17, 46, 8, "#7fb0c6")
    art.rect(1, 17, 46, 2, "#c7ecf7")
    art.outline()
    return art


def diner_table():
    art = Canvas(76, 44, 3)
    for x in (2, 60):
        art.rect(x, 14, 14, 12, "#c8453d")
        art.rect(x, 14, 14, 3, "#e8695f")
        art.rect(x + 5, 26, 4, 12, "#6d7486")
        art.rect(x + 1, 38, 12, 3, "#4c566c")
    legs(art, 20, 28, 36, 14, WOOD_DARK)
    art.block(17, 12, 42, 17, "#b8764a")
    art.ellipse(28, 19, 6, 3, "#fbfaf3")
    art.rect(25, 15, 7, 4, "#d9a441")
    art.rect(25, 17, 7, 1, "#5cb86a")
    art.ellipse(47, 21, 6, 3, "#fbfaf3")
    art.rect(44, 18, 6, 3, "#8a4f38")
    art.outline()
    return art


def round_table():
    art = Canvas(78, 48, 6)
    for x, flip in ((2, 1), (62, -1)):
        art.rect(x + (0 if flip == 1 else 11), 8, 3, 32, WOOD_DARK)
        art.rect(x, 24, 14, 5, "#9a5f3f")
        art.rect(x + (11 if flip == 1 else 0), 28, 3, 12, WOOD_DARK)
    art.rect(36, 28, 6, 14, WOOD_DARK)
    art.rect(28, 41, 22, 3, WOOD_DARK)
    art.ellipse(39, 22, 24, 11, "#5a3024")
    art.ellipse(39, 20, 24, 11, "#9a5f3f")
    art.ellipse(39, 19, 21, 8, "#ad7049")
    mug(art, 24, 15, "#efe6d0")
    mug(art, 48, 19, "#efe6d0")
    art.rect(36, 10, 3, 8, "#5cb86a")
    art.rect(35, 8, 5, 4, "#e2483d")
    art.rect(38, 21, 8, 5, "#f2d06a")
    art.outline()
    return art


def coffee_bar():
    art = Canvas(116, 56, 6)
    art.block(1, 16, 114, 12, "#c98d58")
    art.rect(2, 28, 112, 26, "#7a4430")
    for x in range(5, 110, 11):
        art.rect(x, 29, 2, 24, "#5a3024")
    art.block(8, 1, 26, 21, "#aab3c4")
    art.rect(11, 5, 20, 5, "#525b70")
    art.rect(13, 13, 5, 6, "#2f3545")
    art.rect(23, 13, 5, 6, "#2f3545")
    art.rect(27, 5, 3, 2, "#e2483d")
    art.box(50, 5, 30, 17, "#cfe9ee", "#7fa8b4")
    for x in (53, 62, 71):
        art.ellipse(x + 3, 12, 3, 2, "#d9a441")
        art.ellipse(x + 3, 18, 3, 2, "#b8453f")
    art.block(92, 7, 17, 14, "#525b70")
    art.rect(94, 9, 8, 4, "#8fe08a")
    mug(art, 40, 14, "#efe6d0")
    art.outline()
    return art


def vending():
    art = Canvas(40, 66, 4)
    art.block(1, 1, 38, 64, "#b8383a")
    art.rect(5, 6, 22, 40, "#1b2438")
    for row in range(5):
        for col in range(4):
            art.rect(7 + col * 5, 8 + row * 8, 4, 5, art.rng.choice(BOOKS))
        art.rect(6, 14 + row * 8, 20, 1, "#5d667a")
    art.rect(30, 10, 6, 9, "#d5dbe6")
    art.rect(31, 22, 4, 8, "#2f3545")
    art.rect(6, 51, 20, 8, "#24232d")
    art.line(8, 9, 20, 32, "#a9d3e0")
    art.outline()
    return art


def stool():
    art = Canvas(18, 24)
    art.ellipse(9, 6, 7, 3, "#c8453d")
    art.rect(2, 6, 15, 3, "#8f2c2a")
    art.rect(8, 9, 3, 11, "#6d7486")
    art.rect(4, 20, 11, 2, "#4c566c")
    art.outline()
    return art


def bar_shelf():
    art = Canvas(72, 60, 9)
    art.block(1, 1, 70, 58, "#6e3f2c")
    for row in range(3):
        y = 6 + row * 17
        art.rect(4, y, 64, 14, "#2c1b1c")
        for x in range(6, 64, 5):
            if art.rng.random() < 0.8:
                color = art.rng.choice(("#5cb86a", "#b05ad0", "#e07a3a", "#4a90c0", "#d9d4c5"))
                art.rect(x, y + 5, 3, 9, color)
                art.rect(x + 1, y + 2, 1, 3, color)
                art.dot(x, y + 6, "#ffffff")
    return art


def party_table():
    art = Canvas(150, 62, 12)
    art.block(1, 22, 148, 20, "#f4f1e6")
    art.rect(2, 42, 146, 15, "#d9d4e4")
    for x in range(2, 148, 12):
        art.ellipse(x + 6, 43, 6, 5, ("#e2483d", "#f2c14e", "#4fb0c6")[x // 12 % 3])
    art.rect(8, 57, 4, 4, WOOD_DARK)
    art.rect(138, 57, 4, 4, WOOD_DARK)
    art.rect(58, 18, 34, 14, "#f7c6d4")
    art.rect(58, 18, 34, 4, "#ffffff")
    art.rect(64, 9, 22, 10, "#f7c6d4")
    art.rect(64, 9, 22, 3, "#ffffff")
    for i, x in enumerate((67, 72, 77, 82)):
        art.rect(x, 3, 2, 6, ("#4fb0c6", "#e2483d", "#8bc34a", "#b05ad0")[i])
        art.rect(x, 1, 2, 2, "#ffd34a")
    for x in (14, 34, 106, 128):
        art.ellipse(x, 31, 8, 4, "#c9c3d8")
    art.rect(9, 26, 11, 5, "#d9a441")
    art.rect(29, 25, 10, 6, "#b8453f")
    art.ellipse(106, 28, 6, 3, "#8bc34a")
    art.rect(123, 26, 10, 4, "#e8b86a")
    for x, c in ((46, "#5cb86a"), (97, "#b05ad0"), (118, "#e07a3a")):
        art.rect(x, 17, 4, 12, c)
        art.rect(x + 1, 13, 2, 4, c)
    art.outline()
    return art


def balloons():
    art = Canvas(38, 62)
    for x, y, c in ((11, 13, "#e2483d"), (27, 11, "#4fb0c6"), (19, 24, "#f2c14e")):
        art.line(x, y + 8, 19, 56, "#d9d4c5")
        art.ellipse(x, y, 7, 9, c)
        art.rect(x - 4, y - 5, 2, 4, shade(c, 1.5))
    art.rect(15, 54, 8, 5, "#8a6fb0")
    art.outline()
    return art


def banner():
    art = Canvas(190, 34)
    glyphs = {"W": "101101101111101", "E": "111100110100111", "L": "100100100100111", "C": "111100100100111", "O": "111101101101111",
              "M": "101111111101101", "H": "101101111101101", " ": "0" * 15}
    colors = ("#e2483d", "#f2a23a", "#4fb0c6", "#8bc34a", "#b05ad0")
    for n, letter in enumerate("WELCOME HOME"):
        x, sag = 6 + n * 15, int(6 * math.sin(math.pi * (n + 0.5) / 12))
        art.line(x - 3, 3 + sag, x + 13, 3 + sag, "#6e3f2c")
        if letter == " ":
            continue
        art.rect(x, 4 + sag, 13, 17, colors[n % 5])
        for i in range(6):
            art.rect(x + i, 21 + sag + i // 2, 13 - i * 2, 1, colors[n % 5])
        for i, bit in enumerate(glyphs[letter]):
            if bit == "1":
                art.rect(x + 2 + (i % 3) * 3, 6 + sag + (i // 3) * 3, 3, 3, "#fffdf2")
    art.outline()
    return art


def gifts():
    art = Canvas(48, 34)
    for x, y, w, h, c, r in ((2, 12, 20, 20, "#4fb0c6", "#fffdf2"), (24, 16, 22, 16, "#e2483d", "#f2c14e"), (14, 4, 16, 12, "#8bc34a", "#b05ad0")):
        art.block(x, y, w, h, c)
        art.rect(x + w // 2 - 1, y + 1, 3, h - 2, r)
        art.rect(x + w // 2 - 4, y - 2, 4, 3, r)
        art.rect(x + w // 2 + 1, y - 2, 4, 3, r)
    art.outline()
    return art


def speaker():
    art = Canvas(30, 52)
    art.block(1, 1, 28, 50, "#2f3040")
    for y, r in ((14, 7), (34, 10)):
        art.ellipse(15, y, r, r, "#14141c")
        art.ellipse(15, y, r - 3, r - 3, "#4c4f66")
        art.ellipse(15, y, 2, 2, "#8b95a8")
    return art


def boss_desk():
    art = Canvas(110, 56, 3)
    art.block(1, 14, 108, 14, "#7a3f2a")
    art.rect(2, 28, 106, 26, "#5a2c20")
    for x in (6, 40, 74):
        art.box(x, 32, 30, 18, "#6b3626", "#3a1c16")
        art.rect(x + 13, 39, 5, 2, "#e0c070")
    monitor(art, 42, 1, False)
    art.rect(16, 11, 14, 3, "#d9b13c")
    art.rect(18, 17, 16, 7, "#f4f1e6")
    art.rect(82, 5, 3, 11, "#d9b13c")
    art.rect(77, 3, 13, 5, "#3f8a5a")
    art.outline()
    return art


def rug(color):
    art = Canvas(150, 84)
    art.rect(2, 2, 146, 80, color)
    art.rect(6, 6, 138, 72, shade(color, 1.25))
    art.rect(8, 8, 134, 68, color)
    for x in range(18, 136, 20):
        for y in (24, 42, 60):
            art.rect(x, y - 3, 2, 8, shade(color, 1.2))
            art.rect(x - 3, y, 8, 2, shade(color, 1.2))
    for y in range(3, 81, 4):
        art.rect(0, y, 2, 2, "#e8d3a4")
        art.rect(148, y, 2, 2, "#e8d3a4")
    return art


# ---- things that hang on walls

def clock():
    art = Canvas(22, 22)
    art.ellipse(11, 11, 9, 9, "#4c5a78")
    art.ellipse(11, 11, 7, 7, "#fbfaf3")
    art.line(11, 11, 11, 6, INK)
    art.line(11, 11, 15, 13, "#c8453d")
    art.outline()
    return art


def paper(seed, color="#fbfaf3"):
    art = Canvas(18, 24, seed)
    art.box(1, 1, 16, 22, color, "#6d7486")
    for y in range(5, 20, 3):
        art.rect(4, y, art.rng.randrange(4, 11), 1, "#7a8194")
    return art


def painting():
    art = Canvas(38, 44)
    art.block(1, 1, 36, 42, "#8a4f38")
    art.rect(5, 5, 28, 34, "#4aa0e0")
    art.rect(8, 9, 10, 3, "#f4f8ff")
    art.rect(22, 13, 8, 2, "#f4f8ff")
    art.rect(5, 31, 28, 8, "#5cb04a")
    art.ellipse(17, 21, 7, 7, "#3c8a3a")
    art.rect(16, 27, 3, 8, "#8a5534")
    return art


def whiteboard():
    art = Canvas(72, 40, 4)
    art.block(1, 1, 70, 36, "#aab3c4")
    art.rect(4, 4, 64, 29, "#f6f8fb")
    for i, c in enumerate(("#c8453d", "#3f7fb0", "#4f9a56")):
        art.line(8, 10 + i * 8, 26 + i * 3, 9 + i * 7, c)
    art.box(44, 9, 9, 11, "#f2d06a", "#c9a53a")
    art.box(56, 16, 9, 11, "#f2a0b0", "#c06a7a")
    art.rect(26, 34, 14, 3, "#3f7fb0")
    return art


def menu_board():
    art = Canvas(76, 44, 7)
    art.block(1, 1, 74, 42, "#a8683f")
    art.rect(4, 4, 68, 36, "#23282f")
    glyphs = {"M": "101111111101101", "E": "111100110100111", "N": "101111111111101", "U": "101101101101111"}
    for n, letter in enumerate("MENU"):
        for i, bit in enumerate(glyphs[letter]):
            if bit == "1":
                art.rect(8 + n * 9 + (i % 3) * 2, 8 + (i // 3) * 2, 2, 2, "#f4f1e6")
    for y in range(23, 38, 4):
        art.rect(8, y, art.rng.randrange(12, 24), 1, "#c9d0cc")
        art.rect(42, y, art.rng.randrange(8, 22), 1, "#c9d0cc")
    art.ellipse(59, 14, 6, 4, "#e8d3a4")
    return art


def window(broken):
    art = Canvas(52, 40, 6)
    art.block(1, 1, 50, 38, "#8b95a8")
    art.rect(4, 4, 44, 32, "#4d8aa4")
    art.rect(4, 22, 44, 14, "#39677e")
    for x, h in ((7, 12), (15, 18), (24, 9), (31, 21), (40, 14)):
        art.rect(x, 36 - h, 7, h, "#2b4a5e")
    if broken:
        for i in range(44):
            t, b = art.rng.randrange(0, 9), art.rng.randrange(0, 9)
            art.rect(4 + i, 4 + t, 1, 32 - t - b, "#141a2a")
        art.rect(4, 4, 4, 32, "#4d8aa4")
    else:
        art.rect(25, 4, 2, 32, "#8b95a8")
        for i in range(10):
            art.rect(8 + i, 20 - i, 3, 1, "#9fd0e0")
    return art


def doorway(kind):
    """kind: up, down or locked"""
    art = Canvas(60, 58)
    art.block(1, 1, 58, 57, "#6d7486")
    art.rect(6, 7, 48, 51, "#12131c")
    if kind == "locked":
        for x in (6, 30):
            art.block(x, 7, 24, 51, "#8f9aad")
            art.box(x + 6, 14, 12, 14, "#33485c", "#525b70")
        art.rect(26, 34, 3, 8, "#2f3545")
        art.rect(31, 34, 3, 8, "#2f3545")
        for x in range(6, 54, 6):
            art.rect(x, 50, 3, 4, "#e2b53a")
        art.rect(27, 2, 6, 4, "#e2483d")
    else:
        for i in range(7):
            y = 50 - i * 6 if kind == "up" else 16 + i * 6
            glow = 0.55 + i * 0.09 if kind == "up" else 0.35 + i * 0.1
            inset = i * 2 if kind == "up" else (6 - i) * 2
            art.rect(7 + inset, y, 46 - inset * 2, 6, shade("#a4adbe", glow))
            art.rect(7 + inset, y, 46 - inset * 2, 1, shade("#d5dbe6", glow))
        art.rect(27, 2, 6, 4, "#5cd06a")
    return art


def exit_mat():
    art = Canvas(56, 26)
    for i in range(24):
        art.rect(4 - i // 8, i, 48 + i // 4, 1, (255, 246, 200, 40 + i * 3))
    art.rect(8, 8, 40, 14, "#4a5570")
    art.rect(10, 10, 36, 10, "#5f6c8c")
    return art


# ---- puzzle things

def note():
    art = Canvas(16, 20)
    art.rect(2, 2, 12, 15, "#fff6c9")
    art.rect(2, 2, 12, 3, "#f2d06a")
    for y in (7, 10, 13):
        art.rect(4, y, 8 if y != 13 else 5, 1, "#8a7a50")
    art.outline()
    return art


def keypad():
    art = Canvas(20, 28)
    art.block(1, 1, 18, 26, "#525b70")
    art.rect(4, 4, 12, 5, "#8fe08a")
    for i in range(9):
        art.rect(4 + (i % 3) * 4, 12 + (i // 3) * 4, 3, 3, "#d5dbe6")
    return art


def card_reader():
    art = Canvas(20, 28)
    art.block(1, 1, 18, 26, "#525b70")
    art.rect(4, 4, 12, 7, "#24304a")
    art.rect(6, 7, 8, 1, "#4fb0c6")
    art.rect(4, 15, 12, 2, INK)
    art.rect(12, 20, 3, 3, "#e2483d")
    return art


def switch(color, on):
    art = Canvas(22, 30)
    art.block(1, 1, 20, 28, "#c5ccd8")
    art.rect(4, 4, 14, 4, color)
    art.rect(8, 10, 6, 15, "#2f3545")
    art.rect(6, 10 if on else 19, 10, 6, "#5cd06a" if on else shade(color, 0.8))
    art.rect(6, 10 if on else 19, 10, 1, "#ffffff")
    return art


def fuse_box():
    art = Canvas(38, 42)
    art.block(1, 1, 36, 40, "#8b95a8")
    art.rect(5, 5, 28, 32, "#24232d")
    for i, c in enumerate(("#e2483d", "#f2c14e", "#4fb0c6", "#8bc34a", "#b05ad0")):
        art.line(7, 9 + i * 6, 17, 9 + i * 6, c)
        art.line(22, 9 + (i * 3 % 5) * 6, 31, 9 + (i * 3 % 5) * 6, c)
    art.rect(17, 14, 5, 5, "#f2e14e")
    return art


def jukebox():
    art = Canvas(46, 66)
    art.block(3, 12, 40, 52, "#8a3f5a")
    art.ellipse(23, 16, 19, 14, "#a84e6e")
    art.ellipse(23, 16, 14, 9, "#24232d")
    for x, y, c in ((9, 30, "#e2483d"), (24, 30, "#4a90e0"), (9, 44, "#5cd06a"), (24, 44, "#f2c14e")):
        art.block(x, y, 13, 12, c)
    art.rect(15, 14, 16, 3, "#f2c14e")
    art.outline()
    return art


# ---- floors, walls and marks on the ground

def floor_tile(kind):
    art = Canvas(24, 24, 5)
    if kind == "office":
        art.rect(0, 0, 24, 24, "#dfa06c")
        for y in (0, 12):
            art.rect(0, y + 11, 24, 1, "#b8764a")
            x = 6 if y else 18
            art.rect(x, y, 1, 12, "#b8764a")
            art.rect(x + 1, y, 5, 1, "#f0bd8a")
            art.dot(x - 2, y + 3, "#b8764a")
            art.dot(x + 3, y + 8, "#b8764a")
        art.speckle(0, 0, 24, 24, ["#d5945f", "#e8ab78"], 0.04)
    elif kind in ("kitchen", "cafe"):
        dark, light = ("#3c3f4d", "#e4e2ee") if kind == "kitchen" else ("#373c4c", "#cfcfba")
        for y in range(2):
            for x in range(2):
                c = light if (x + y) % 2 else dark
                art.rect(x * 12, y * 12, 12, 12, c)
                art.rect(x * 12, y * 12, 12, 1, shade(c, 1.12))
                art.rect(x * 12, y * 12 + 11, 12, 1, shade(c, 0.86))
    elif kind == "party":
        art.rect(0, 0, 24, 24, "#9a6b34")
        for y in range(0, 24, 6):
            art.rect(0, y, 24, 1, "#7d5428")
            art.rect((y * 5) % 24, y, 1, 6, "#7d5428")
        art.speckle(0, 0, 24, 24, ["#a87a40", "#8d602d"], 0.08)
    else:
        base = {"lobby": "#c3c9d4", "archive": "#d9e2ec", "boss": "#6b3d4a"}[kind]
        art.rect(0, 0, 24, 24, base)
        if kind == "boss":
            art.speckle(0, 0, 24, 24, ["#754453", "#613642"], 0.25)
            art.rect(11, 11, 2, 2, "#8a5563")
            art.rect(0, 0, 2, 2, "#8a5563")
        else:
            art.rect(0, 23, 24, 1, shade(base, 0.86))
            art.rect(23, 0, 1, 24, shade(base, 0.86))
            art.rect(0, 0, 23, 1, shade(base, 1.06))
            art.speckle(0, 0, 24, 24, [shade(base, 0.96), shade(base, 1.03)], 0.06)
            if kind == "lobby":
                art.line(4, 17, 11, 12, shade(base, 0.92))
    return art


def wall_tile(kind):
    art = Canvas(24, 56, 5)
    top, low, line = {
        "lobby": ("#8d9bb5", "#5f6c88", "#3b4257"), "office": ("#bfcadb", "#74829f", "#8a4f38"),
        "kitchen": ("#cfc6e6", "#a99fcc", "#6b5f8f"), "cafe": ("#c2a27c", "#3f9db0", "#2d6a7a"),
        "archive": ("#eee6d2", "#c9b18a", "#7a4430"), "boss": ("#4f3a52", "#6e3f2c", "#33222e"),
        "party": ("#8a4a30", "#7a3f28", "#5a2c20")}[kind]
    art.rect(0, 0, 24, 56, top)
    art.rect(0, 30, 24, 26, low)
    if kind == "office":
        for y in range(30, 52):
            for x in range(y % 2, 24, 2):
                art.dot(x, y, shade(low, 0.84))
    if kind == "kitchen":
        for x in (0, 8, 16):
            art.rect(x, 0, 1, 56, shade(top, 0.9))
    if kind in ("archive", "boss"):
        art.box(3, 34, 18, 15, shade(low, 1.08), shade(low, 0.75))
    if kind == "party":
        for y in range(0, 52, 9):
            art.rect(0, y, 24, 2, "#a8603f")
            art.rect(0, y + 7, 24, 2, "#54281c")
    art.rect(0, 29, 24, 2, line)
    art.rect(0, 51, 24, 5, line)
    art.rect(0, 51, 24, 1, shade(line, 1.3))
    return art


def splat(seed, color):
    art = Canvas(44, 28, seed)
    for _ in range(9):
        art.ellipse(art.rng.randrange(12, 32), art.rng.randrange(9, 19), art.rng.randrange(3, 9), art.rng.randrange(2, 6), color)
    for _ in range(12):
        art.rect(art.rng.randrange(2, 41), art.rng.randrange(2, 26), 2, 1, color)
    return art


def loose_papers():
    art = Canvas(50, 32, 4)
    for x, y in ((3, 6), (20, 2), (12, 17), (33, 13)):
        art.box(x, y, 12, 10, "#f4f1e6", "#aeb4c2")
        art.rect(x + 2, y + 3, 7, 1, "#8a8f9c")
        art.rect(x + 2, y + 6, 5, 1, "#8a8f9c")
    return art


def rubble():
    art = Canvas(52, 32, 9)
    for _ in range(26):
        c = art.rng.choice(("#8b95a8", "#6d7486", "#a4adbe", "#9fd0e0"))
        art.rect(art.rng.randrange(3, 44), art.rng.randrange(5, 26), art.rng.randrange(2, 8), art.rng.randrange(2, 5), c)
    art.outline()
    return art


if __name__ == "__main__":
    pictures = {
        "desk": desk(), "deskbroken": desk(False), "desk2": desk(True, "#dd8145"), "chair": chair(), "reception": reception(),
        "bookshelf": bookshelf(1), "bookshelf2": bookshelf(2, True), "cabinet": cabinet(), "copier": copier(), "boxes": boxes(),
        "cooler": cooler(), "plant": plant(), "trash": trash(), "sofa": sofa(), "sofa2": sofa("#8a3f4a"), "lowtable": low_table(),
        "meeting": meeting_table(), "fridge": fridge(), "counter": counter(), "sink": sink(), "stove": stove(), "island": island(),
        "cupboard": wall_cupboard(), "hood": hood(), "diner": diner_table(), "roundtable": round_table(), "coffeebar": coffee_bar(),
        "vending": vending(), "stool": stool(), "barshelf": bar_shelf(), "partytable": party_table(), "balloons": balloons(),
        "banner": banner(), "gifts": gifts(), "speaker": speaker(), "bossdesk": boss_desk(), "rug": rug("#3f6a4a"), "rug2": rug("#8a2f3a"),
        "clock": clock(), "paper": paper(1), "paper2": paper(2, "#cfe6d0"), "painting": painting(), "whiteboard": whiteboard(),
        "menu": menu_board(), "window": window(False), "windowbroken": window(True), "stairsup": doorway("up"),
        "stairsdown": doorway("down"), "stairslocked": doorway("locked"), "exitmat": exit_mat(), "note": note(), "keypad": keypad(),
        "cardreader": card_reader(), "fusebox": fuse_box(), "jukebox": jukebox(), "blood": splat(1, (120, 30, 30, 170)),
        "slime": splat(2, (120, 150, 40, 150)), "papers": loose_papers(), "rubble": rubble(),
    }
    for name, color in (("yellow", "#f2c14e"), ("green", "#5cb85a"), ("blue", "#4a90e0"), ("red", "#e2483d")):
        pictures["switch_" + name] = switch(color, False)
        pictures["switch_" + name + "_on"] = switch(color, True)
    for kind in ("lobby", "office", "kitchen", "cafe", "archive", "boss", "party"):
        pictures["floor_" + kind] = floor_tile(kind)
        pictures["wall_" + kind] = wall_tile(kind)
    for name, art in pictures.items():
        art.save("inside/" + name)
