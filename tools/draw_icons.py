# Draws the shop, hint and item icons.  Run: python3 tools/draw_icons.py
from pixel import Canvas, INK, shade

STEEL, DARK, GRIP = "#8b95a8", "#4c566c", "#8a5534"


def cart():
    art = Canvas(28, 26)
    art.rect(1, 3, 5, 2, "#f4f1e6")
    art.line(5, 4, 9, 17, "#f4f1e6")
    art.line(6, 4, 10, 17, "#f4f1e6")
    for i in range(9):
        art.rect(7 + i // 4, 6 + i, 19 - i // 2, 1, "#f2c14e" if i % 3 else "#d9a030")
    for x in range(11, 25, 4):
        art.rect(x, 6, 1, 9, "#b8842a")
    art.rect(9, 17, 15, 2, "#f4f1e6")
    for x in (12, 21):
        art.ellipse(x, 22, 2, 2, "#d5dbe6")
    art.outline()
    return art


def bulb():
    art = Canvas(28, 28)
    art.ellipse(14, 11, 8, 8, "#ffe27a")
    art.ellipse(12, 9, 4, 4, "#fff6c9")
    art.rect(11, 18, 7, 3, "#ffe27a")
    art.line(12, 12, 14, 15, "#d9902a")
    art.line(16, 12, 14, 15, "#d9902a")
    art.rect(11, 21, 7, 4, STEEL)
    art.rect(11, 22, 7, 1, DARK)
    art.rect(12, 25, 5, 1, DARK)
    art.outline()
    return art


def bandage():
    art = Canvas(36, 28)
    art.block(4, 5, 28, 19, "#f4f1e6")
    art.rect(15, 8, 6, 13, "#e2483d")
    art.rect(11, 12, 14, 5, "#e2483d")
    art.rect(13, 2, 10, 3, "#c9c3b4")
    art.outline()
    return art


def ammo():
    art = Canvas(36, 28)
    for x in (5, 13, 21):
        art.rect(x, 7, 6, 14, "#d9a030")
        art.rect(x, 7, 2, 14, "#f2d06a")
        art.rect(x + 1, 3, 4, 4, "#b8653a")
        art.rect(x, 20, 6, 3, "#8a6420")
    art.block(3, 14, 28, 12, "#5a7a3a")
    art.rect(12, 18, 10, 3, "#f2d06a")
    art.outline()
    return art


def rifle():
    art = Canvas(64, 24)
    art.rect(1, 9, 14, 7, GRIP)
    art.rect(13, 8, 24, 6, DARK)
    art.rect(37, 9, 24, 2, STEEL)
    art.rect(30, 12, 14, 3, GRIP)
    art.rect(20, 3, 13, 3, INK)
    art.rect(24, 6, 3, 2, STEEL)
    art.rect(20, 14, 4, 7, GRIP)
    art.rect(27, 14, 4, 5, DARK)
    art.outline()
    return art


def smg():
    art = Canvas(64, 24)
    art.rect(12, 6, 32, 7, DARK)
    art.rect(12, 6, 32, 2, STEEL)
    art.rect(44, 8, 9, 3, STEEL)
    art.rect(3, 7, 9, 2, STEEL)
    art.rect(3, 7, 2, 8, STEEL)
    art.rect(18, 13, 5, 8, GRIP)
    art.rect(30, 13, 5, 10, "#2f3545")
    art.outline()
    return art


def machinegun():
    art = Canvas(64, 26)
    art.rect(1, 7, 12, 8, DARK)
    art.rect(13, 5, 26, 9, "#5a7a3a")
    art.rect(13, 5, 26, 2, shade("#5a7a3a", 1.3))
    art.rect(39, 7, 23, 4, STEEL)
    for x in range(42, 60, 4):
        art.rect(x, 7, 1, 4, DARK)
    art.rect(17, 14, 4, 8, GRIP)
    art.rect(25, 14, 11, 9, "#3f5a2a")
    art.line(50, 11, 46, 22, STEEL)
    art.line(51, 11, 56, 22, STEEL)
    art.outline()
    return art


def minigun():
    art = Canvas(64, 28)
    art.rect(4, 6, 24, 14, DARK)
    art.rect(4, 6, 24, 3, STEEL)
    for y in (6, 10, 14, 18):
        art.rect(28, y, 32, 2, STEEL)
        art.rect(28, y + 1, 32, 1, DARK)
    for x in (30, 43, 56):
        art.rect(x, 5, 3, 16, "#d9a030")
    art.rect(10, 1, 12, 3, INK)
    art.rect(10, 1, 2, 5, INK)
    art.rect(20, 1, 2, 5, INK)
    art.rect(8, 20, 5, 7, GRIP)
    art.rect(16, 20, 9, 6, "#b8653a")
    art.outline()
    return art


def pistol():
    art = Canvas(64, 24)
    art.rect(18, 5, 26, 6, STEEL)
    art.rect(18, 5, 26, 2, "#c5ccd8")
    art.rect(20, 11, 7, 11, GRIP)
    art.rect(28, 11, 6, 4, DARK)
    art.outline()
    return art


if __name__ == "__main__":
    for name, art in {"cart": cart(), "bulb": bulb(), "bandage": bandage(), "ammo": ammo(), "gun0": pistol(), "gun1": rifle(),
                      "gun2": smg(), "gun3": machinegun(), "gun4": minigun()}.items():
        art.save("icons/" + name)
