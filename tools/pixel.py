# A tiny pixel art canvas that saves PNG files using only plain Python.
import os
import random
import struct
import zlib

ART_FOLDER = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "art")
INK = "#1b1a26"


def rgba(color):
    if color is None:
        return (0, 0, 0, 0)
    if isinstance(color, tuple):
        return color
    color = color.lstrip("#")
    parts = [int(color[i:i + 2], 16) for i in range(0, len(color), 2)]
    return tuple(parts) if len(parts) == 4 else (*parts, 255)


def shade(color, amount):
    """Makes a color lighter (amount > 1) or darker (amount < 1)."""
    r, g, b, a = rgba(color)
    return tuple(max(0, min(255, int(c * amount))) for c in (r, g, b)) + (a,)


class Canvas:
    def __init__(self, width, height, seed=1):
        self.w, self.h = width, height
        self.px = [[(0, 0, 0, 0)] * width for _ in range(height)]
        self.rng = random.Random(seed)

    def dot(self, x, y, color):
        x, y = int(x), int(y)
        if 0 <= x < self.w and 0 <= y < self.h:
            self.px[y][x] = rgba(color)

    def get(self, x, y):
        return self.px[y][x] if 0 <= x < self.w and 0 <= y < self.h else (0, 0, 0, 0)

    def rect(self, x, y, w, h, color):
        for yy in range(int(y), int(y + h)):
            for xx in range(int(x), int(x + w)):
                self.dot(xx, yy, color)

    def box(self, x, y, w, h, color, edge=INK):
        """A filled rectangle with an outline."""
        self.rect(x, y, w, h, edge)
        self.rect(x + 1, y + 1, w - 2, h - 2, color)

    def block(self, x, y, w, h, color, edge=INK):
        """A box with a light top left and a dark bottom right."""
        self.box(x, y, w, h, color, edge)
        self.rect(x + 1, y + 1, w - 2, 1, shade(color, 1.22))
        self.rect(x + 1, y + 1, 1, h - 2, shade(color, 1.12))
        self.rect(x + 1, y + h - 2, w - 2, 1, shade(color, 0.76))
        self.rect(x + w - 2, y + 2, 1, h - 3, shade(color, 0.84))

    def ellipse(self, cx, cy, rx, ry, color, edge=None):
        for y in range(int(cy - ry), int(cy + ry) + 1):
            for x in range(int(cx - rx), int(cx + rx) + 1):
                d = ((x - cx) / max(rx, .5)) ** 2 + ((y - cy) / max(ry, .5)) ** 2
                if d <= 1.0:
                    self.dot(x, y, color)
        if edge:
            self.outline(edge)

    def line(self, x0, y0, x1, y1, color):
        steps = max(abs(x1 - x0), abs(y1 - y0), 1)
        for i in range(steps + 1):
            self.dot(round(x0 + (x1 - x0) * i / steps), round(y0 + (y1 - y0) * i / steps), color)

    def speckle(self, x, y, w, h, colors, chance):
        """Sprinkles pixels, but only over ones that are already drawn."""
        for yy in range(int(y), int(y + h)):
            for xx in range(int(x), int(x + w)):
                if self.get(xx, yy)[3] and self.rng.random() < chance:
                    self.dot(xx, yy, self.rng.choice(colors))

    def outline(self, color=INK):
        """Draws a one pixel line around everything on the canvas."""
        edge = [(x, y) for y in range(self.h) for x in range(self.w)
                if self.px[y][x][3] == 0 and any(
                    self.get(x + dx, y + dy)[3] == 255 for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)))]
        for x, y in edge:
            self.dot(x, y, color)

    def paste(self, other, x, y):
        for yy in range(other.h):
            for xx in range(other.w):
                if other.px[yy][xx][3]:
                    self.dot(x + xx, y + yy, other.px[yy][xx])

    def flipped(self):
        copy = Canvas(self.w, self.h)
        copy.px = [row[::-1] for row in self.px]
        return copy

    def save(self, name):
        path = os.path.join(ART_FOLDER, name + ".png")
        os.makedirs(os.path.dirname(path), exist_ok=True)
        raw = b"".join(b"\0" + bytes(v for p in row for v in p) for row in self.px)

        def chunk(kind, data):
            body = kind + data
            return struct.pack(">I", len(data)) + body + struct.pack(">I", zlib.crc32(body))

        with open(path, "wb") as f:
            f.write(b"\x89PNG\r\n\x1a\n")
            f.write(chunk(b"IHDR", struct.pack(">IIBBBBB", self.w, self.h, 8, 6, 0, 0, 0)))
            f.write(chunk(b"IDAT", zlib.compress(raw, 9)))
            f.write(chunk(b"IEND", b""))
