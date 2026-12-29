# Draws everything outdoors.  Run: python3 tools/draw_outside.py
import math

from pixel import Canvas, INK, shade


def leaf_ball(art, cx, cy, r, base):
    art.ellipse(cx, cy, r, r * 0.9, shade(base, 0.62))
    art.ellipse(cx - 1, cy - 2, r - 2, r * 0.9 - 2, shade(base, 0.82))
    art.ellipse(cx - 2, cy - 4, r * 0.72, r * 0.6, base)
    for _ in range(int(r * r * 0.55)):
        a, d = art.rng.random() * math.tau, art.rng.random() ** 0.5
        x, y = cx + math.cos(a) * d * (r - 2), cy + math.sin(a) * d * (r * 0.9 - 2)
        light = 1.28 if (y - cy) + (x - cx) * 0.5 < -r * 0.15 else 0.72
        art.rect(x, y, 2, 1, shade(base, light))


def tree(base, seed):
    art = Canvas(56, 68, seed)
    art.rect(24, 44, 9, 20, "#6b4530")
    art.rect(24, 44, 3, 20, "#8a5c3d")
    art.rect(31, 44, 2, 20, "#4a2f24")
    art.rect(21, 62, 15, 3, "#5a3a2a")
    art.rect(25, 52, 1, 6, "#4a2f24")
    leaf_ball(art, 17, 33, 14, base)
    leaf_ball(art, 39, 33, 14, base)
    leaf_ball(art, 28, 21, 18, base)
    art.outline()
    return art


def dead_tree():
    art = Canvas(48, 60, 3)
    wood, dark = "#6a5a50", "#463a36"
    art.rect(20, 24, 7, 33, wood)
    art.rect(25, 24, 2, 33, dark)
    art.rect(17, 55, 13, 3, wood)
    for x0, y0, x1, y1 in ((22, 28, 8, 12), (12, 17, 5, 17), (24, 26, 38, 10), (32, 17, 42, 19), (23, 25, 22, 5), (22, 12, 28, 4)):
        for t in range(3 if y0 > 20 else 2):
            art.line(x0 + t, y0, x1 + t, y1, wood if t < 2 else dark)
    art.outline()
    return art


def bush():
    art = Canvas(34, 24, 5)
    leaf_ball(art, 10, 14, 8, "#4f8f3e")
    leaf_ball(art, 23, 14, 8, "#4f8f3e")
    leaf_ball(art, 16, 11, 9, "#4f8f3e")
    for x, y in ((9, 12), (17, 7), (24, 13), (19, 16)):
        art.rect(x, y, 2, 2, "#d65a5a")
    art.outline()
    return art


def rock():
    art = Canvas(30, 22, 2)
    art.ellipse(15, 13, 12, 7, "#6d7280")
    art.ellipse(13, 10, 10, 6, "#9097a5")
    art.ellipse(11, 8, 6, 3, "#b3bac6")
    art.line(16, 9, 20, 16, "#5b606d")
    art.rect(20, 16, 5, 2, "#5f8a45")
    art.outline()
    return art


def car(paint):
    art = Canvas(76, 44, 9)
    art.rect(6, 18, 64, 16, paint)
    art.rect(6, 28, 64, 6, shade(paint, 0.7))
    art.rect(18, 7, 36, 12, shade(paint, 1.12))
    art.rect(21, 10, 14, 9, "#33485c")
    art.rect(38, 10, 13, 9, "#33485c")
    art.line(23, 11, 30, 18, "#a9d3e0")
    art.line(27, 11, 24, 17, "#a9d3e0")
    art.rect(41, 13, 6, 6, "#1b1a26")
    art.rect(36, 19, 1, 13, shade(paint, 0.55))
    art.rect(66, 21, 4, 4, "#f0e2a0")
    art.rect(6, 21, 3, 4, "#a83232")
    for x in (18, 57):
        art.ellipse(x, 34, 6, 6, "#24232d")
        art.ellipse(x, 34, 3, 3, "#777c88")
    art.speckle(6, 7, 64, 27, ["#8a4b2a", "#6e3a22", shade(paint, 0.6)], 0.13)
    art.rect(44, 5, 9, 2, "#5f8a45")
    art.rect(8, 16, 8, 2, "#5f8a45")
    art.outline()
    return art


def lamp():
    art = Canvas(24, 66, 4)
    art.rect(10, 10, 3, 52, "#565b6a")
    art.rect(12, 10, 1, 52, "#3b3f4c")
    art.rect(7, 60, 9, 4, "#454956")
    art.rect(10, 7, 11, 3, "#565b6a")
    art.rect(15, 10, 7, 3, "#2f323d")
    art.rect(16, 12, 4, 1, "#d9c987")
    art.rect(8, 40, 7, 1, "#5f8a45")
    art.rect(9, 45, 6, 2, "#4f7a39")
    art.outline()
    return art


def barrel():
    art = Canvas(22, 28, 6)
    art.rect(3, 5, 16, 19, "#a8482f")
    art.rect(3, 5, 3, 19, "#c9654a")
    art.rect(15, 5, 4, 19, "#7c3222")
    art.ellipse(11, 5, 8, 3, "#5b2a20")
    art.rect(3, 11, 16, 1, "#5b2a20")
    art.rect(3, 18, 16, 1, "#5b2a20")
    art.rect(8, 12, 6, 6, "#e0b83e")
    art.rect(10, 13, 2, 3, INK)
    art.outline()
    return art


def crack(art, x, y, w, h):
    """A smashed window: black hole with pale glass teeth."""
    art.rect(x, y, w, h, "#11131c")
    for i in range(w):
        top = art.rng.choice((0, 1, 1, 2, 3, 4))
        low = art.rng.choice((0, 1, 2, 3, 5))
        art.rect(x + i, y, 1, min(top, h), "#4d8296")
        art.rect(x + i, y + h - min(low, h), 1, min(low, h), "#7fb7c4" if i % 3 == 0 else "#4d8296")


def vine(art, x, y, length):
    for i in range(length):
        x += art.rng.choice((-1, 0, 0, 1))
        width = art.rng.choice((2, 3, 4)) if i < length * 0.7 else 2
        art.rect(x, y + i, width, 1, art.rng.choice(("#4f7a39", "#3e632f", "#66944a")))
        if art.rng.random() < 0.25:
            art.rect(x - 2, y + i, 2, 2, "#66944a")


def office():
    """The 7 floor office. The bottom row of pixels is the pavement line."""
    W, H = 330, 490
    art = Canvas(W, H, 11)
    wall, trim, line = "#66718a", "#8792a8", "#3b4257"
    left, right, side = 24, 262, 36
    roof, floor_h = 62, 56
    base = roof + floor_h * 7 + 8

    # the side of the building, getting darker as it goes back
    for i in range(side):
        lift = i // 2
        art.rect(right + i, roof - lift, 1, base - roof, shade(wall, 0.62 - i * 0.004))
    for floor in range(7):
        y = roof + floor * floor_h
        for i in range(5, side - 5):
            if i % 13 < 9:
                glass = "#2c4c60" if (floor * 7 + i // 13) % 5 else "#11131c"
                art.rect(right + i, y + 16 - i // 2, 1, 26, glass)
        for i in range(side):
            art.rect(right + i, y - i // 2, 1, 3, shade(trim, 0.62))

    # the roof
    for i in range(18):
        art.rect(left + i * 2, roof - i, right - left, 1, shade("#565d70", 0.9 + i * 0.012))
    art.speckle(left, roof - 18, W, 18, ["#474d5e", "#6a7185", "#5f8a45"], 0.12)
    art.block(74, 22, 58, 32, "#7b8498")
    art.rect(74, 22, 58, 5, "#99a2b4")
    for y in range(31, 50, 4):
        art.rect(80, y, 24, 2, "#434a5c")
    art.rect(110, 32, 15, 21, "#3b4257")
    art.block(168, 32, 40, 20, "#707a8e")
    art.ellipse(188, 41, 7, 6, "#3b4257")
    art.line(182, 41, 194, 41, "#99a2b4")
    art.line(188, 36, 188, 46, "#99a2b4")
    art.rect(232, 4, 2, 48, "#4b5163")
    art.line(226, 12, 240, 12, "#4b5163")
    art.line(228, 20, 238, 20, "#4b5163")
    art.rect(232, 2, 2, 2, "#e2483d")

    # the front
    art.rect(left, roof, right - left, base - roof, wall)
    art.speckle(left, roof, right - left, base - roof, [shade(wall, 0.9), shade(wall, 1.08)], 0.10)
    art.rect(left - 3, roof - 4, right - left + 6, 8, trim)
    art.rect(left - 3, roof + 3, right - left + 6, 1, line)
    windows = 9
    pitch = (right - left - 10) / windows
    for floor in range(7):
        y = roof + floor * floor_h + 4
        art.rect(left, y + floor_h - 8, right - left, 7, trim)
        art.rect(left, y + floor_h - 8, right - left, 1, shade(trim, 1.2))
        art.rect(left, y + floor_h - 2, right - left, 1, line)
        if floor == 6:
            break
        for n in range(windows):
            x = int(left + 7 + n * pitch)
            w, h = int(pitch) - 5, 34
            art.rect(x - 1, y + 8, w + 2, h + 2, line)
            luck = art.rng.random()
            if luck < 0.20:
                crack(art, x, y + 9, w, h)
            elif luck < 0.27:
                art.rect(x, y + 9, w, h, "#11131c")
                for b in range(3):
                    art.rect(x - 2, y + 12 + b * 10, w + 4, 6, "#8a6142")
                    art.rect(x - 2, y + 17 + b * 10, w + 4, 1, "#5a3d2b")
                    art.dot(x, y + 14 + b * 10, INK)
                    art.dot(x + w, y + 14 + b * 10, INK)
            else:
                party = floor == 0
                glass = "#f0c765" if party else art.rng.choice(("#3f7389", "#376679", "#467f94"))
                art.rect(x, y + 9, w, h, glass)
                art.rect(x, y + 9, w, 3, shade(glass, 0.75))
                art.rect(x, y + 28, w, 2, line)
                for k in range(7):
                    art.rect(x + 4 + k, y + 26 - k * 2, 3, 2, shade(glass, 1.28))
                if luck > 0.84:
                    cx, cy = x + w // 2, y + 22
                    for dx, dy in ((-7, -5), (7, -8), (6, 7), (-6, 8), (1, -11)):
                        art.line(cx, cy, cx + dx, cy + dy, "#c9e4ea")
        for n in range(windows + 1):
            x = int(left + 3 + n * pitch)
            art.rect(x - 1, y + 4, 3, floor_h - 12, shade(wall, 1.14))
            art.rect(x + 2, y + 4, 1, floor_h - 12, shade(wall, 0.72))

    # party streamers on the top floor
    for n in range(28):
        x = left + 8 + n * 8
        art.rect(x, roof + 9 + int(3 * abs(math.sin(n * 0.7))), 5, 4, ("#e2483d", "#f2c14e", "#4fb0c6", "#8bc34a")[n % 4])

    # ground floor: shop windows and the front door
    y = roof + 6 * floor_h + 4
    art.rect(left, y, right - left, base - y, shade(wall, 0.84))
    for x, w, smashed in ((34, 32, True), (70, 32, False), (184, 32, False), (220, 32, True)):
        art.rect(x - 1, y + 7, w + 2, 40, line)
        if smashed:
            crack(art, x, y + 8, w, 38)
        else:
            art.rect(x, y + 8, w, 38, "#3f7389")
            for k in range(12):
                art.rect(x + 6 + k, y + 38 - k * 2, 5, 2, "#5f9db3")
    art.block(108, y - 4, 70, 14, "#2c3148")
    letters = {"O": "111101101101111", "F": "111100110100100", "I": "111010010010111", "C": "111100100100111", "E": "111100110100111"}
    for n, letter in enumerate("OFFICE"):
        for i, bit in enumerate(letters[letter]):
            if bit == "1":
                art.rect(120 + n * 8 + (i % 3) * 2, y - 2 + (i // 3) * 2, 2, 2, "#f2d98a")
    art.rect(116, y + 10, 54, base - y - 10, line)
    art.rect(119, y + 13, 48, base - y - 13, "#0d0f17")
    for x in (119, 160):
        art.rect(x, y + 13, 7, base - y - 13, "#7a4a36")
        art.rect(x + (5 if x == 119 else 0), y + 13, 2, base - y - 13, "#4e2e25")
    art.rect(126, y + 13, 34, 5, "#262a3a")
    art.rect(104, base - 3, 78, 5, "#9aa1ae")
    art.rect(98, base + 2, 90, 5, "#7e8594")

    for x, start, length in ((30, roof, 120), (58, roof, 60), (236, roof + 20, 210), (250, roof, 96), (206, roof + 150, 90), (92, roof + 230, 70)):
        vine(art, x, start, length)
    for x0, y0 in ((66, 200), (150, 142), (216, 300), (44, 330)):
        x, yy = x0, y0
        for _ in range(26):
            art.dot(x, yy, line)
            x += art.rng.choice((-1, 0, 1, 1))
            yy += 1

    # rubble and weeds along the bottom, leaving the door clear
    for _ in range(150):
        x = art.rng.randrange(8, right + side)
        if 96 < x < 190:
            continue
        yy = base - 4 + art.rng.randrange(0, 11)
        color = art.rng.choice(("#7e8594", "#5c6374", "#9aa1ae", "#4f7a39", "#66944a", "#6b5a4a"))
        art.rect(x, yy, art.rng.randrange(2, 8), art.rng.randrange(2, 5), color)
    art.outline()
    cropped = Canvas(W, base + 10)
    cropped.px = art.px[:base + 10]
    return cropped


def arrow():
    art = Canvas(44, 32)
    for i in range(14):
        art.rect(26 + i, 2 + i, 1, 28 - i * 2, "#ffe27a")
    art.rect(4, 11, 22, 10, "#ffe27a")
    art.rect(4, 18, 22, 3, "#e0a93a")
    art.outline()
    return art


if __name__ == "__main__":
    tree("#4c9a45", 1).save("outside/tree")
    tree("#7d9a3f", 2).save("outside/tree2")
    dead_tree().save("outside/deadtree")
    bush().save("outside/bush")
    rock().save("outside/rock")
    car("#5f7f9c").save("outside/car")
    car("#b08a3c").save("outside/car2")
    lamp().save("outside/lamp")
    barrel().save("outside/barrel")
    office().save("outside/office")
    arrow().save("outside/arrow")
