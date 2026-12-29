# Makes all the sound effects with plain Python.  Run: python3 tools/make_sounds.py
import math
import os
import random
import struct
import wave

RATE = 22050
FOLDER = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "sounds")
rng = random.Random(4)


def square(t, freq):
    return 1.0 if (t * freq) % 1 < 0.5 else -1.0


def tone(seconds, freq, volume=0.3, end=None, shape=square, noise=0.0):
    """One note. It slides from freq to end and fades out."""
    samples, phase, count = [], 0.0, int(seconds * RATE)
    for i in range(count):
        part = i / count
        phase += (freq + ((end or freq) - freq) * part) / RATE
        value = shape(phase, 1) * (1 - noise) + rng.uniform(-1, 1) * noise
        fade = min(1, i / 60) * (1 - part) ** 1.5
        samples.append(value * volume * fade)
    return samples


def sine(t, freq):
    return math.sin(t * freq * math.tau)


def saw(t, freq):
    return (t * freq) % 1 * 2 - 1


def mix(*parts):
    longest = max(len(p) for p in parts)
    return [sum(p[i] if i < len(p) else 0 for p in parts) for i in range(longest)]


def groan(seconds, low, volume):
    samples, phase, last = [], 0.0, 0.0
    count = int(seconds * RATE)
    for i in range(count):
        part = i / count
        wobble = 1 + 0.12 * math.sin(part * 31) + 0.05 * math.sin(part * 97)
        phase += low * wobble * (1.25 - part * 0.5) / RATE
        raw = saw(phase, 1) * 0.7 + rng.uniform(-1, 1) * 0.25
        last += (raw - last) * 0.14       # makes it muffled
        samples.append(last * volume * math.sin(math.pi * part) ** 0.6)
    return samples


def save(name, samples):
    os.makedirs(FOLDER, exist_ok=True)
    with wave.open(os.path.join(FOLDER, name + ".wav"), "wb") as f:
        f.setnchannels(1)
        f.setsampwidth(2)
        f.setframerate(RATE)
        f.writeframes(b"".join(struct.pack("<h", int(max(-1, min(1, s)) * 32000)) for s in samples))


def party_song():
    melody = [523, 659, 784, 659, 698, 880, 784, 0, 587, 698, 880, 698, 784, 659, 523, 0,
              523, 659, 784, 1047, 988, 784, 880, 0, 698, 880, 784, 659, 587, 494, 523, 0]
    bass = [131, 131, 175, 196, 147, 175, 196, 131] * 2
    song = []
    for i, note in enumerate(melody):
        lead = tone(0.21, note, 0.10) if note else [0.0] * int(0.21 * RATE)
        low = tone(0.21, bass[i // 2 % 16], 0.13, shape=sine)
        drum = tone(0.05, 90, 0.16, noise=0.8) if i % 2 == 0 else tone(0.03, 400, 0.05, noise=1)
        song += mix(lead, low, drum)
    return song


if __name__ == "__main__":
    save("coin", tone(0.06, 988, 0.16) + tone(0.16, 1319, 0.16))
    save("hurt", tone(0.25, 320, 0.34, 90, noise=0.35))
    save("hit", tone(0.07, 220, 0.2, 90, noise=0.6))
    save("die", tone(0.3, 200, 0.26, 45, noise=0.45))
    save("groan1", groan(1.0, 82, 0.8))
    save("groan2", groan(0.8, 104, 0.8))
    save("roar", groan(1.6, 52, 1.5))
    save("spit", tone(0.18, 700, 0.14, 180, sine, 0.4))
    save("door", tone(0.09, 95, 0.4, 60, noise=0.5) + [0.0] * 1600 + tone(0.2, 70, 0.45, 45, noise=0.4))
    save("reload", tone(0.04, 900, 0.16, noise=0.7) + [0.0] * 1800 + tone(0.06, 500, 0.2, noise=0.7))
    save("click", tone(0.04, 700, 0.16))
    save("wrong", tone(0.14, 160, 0.24) + tone(0.24, 120, 0.24))
    save("buy", tone(0.07, 659, 0.16) + tone(0.07, 784, 0.16) + tone(0.16, 1047, 0.16))
    save("paper", tone(0.12, 3000, 0.10, noise=0.95))
    save("solved", tone(0.1, 523, 0.18) + tone(0.1, 659, 0.18) + tone(0.1, 784, 0.18) + tone(0.3, 1047, 0.18))
    save("gameover", tone(0.22, 392, 0.2) + tone(0.22, 330, 0.2) + tone(0.22, 262, 0.2) + tone(0.5, 196, 0.2))
    for i, freq in enumerate((523, 659, 784, 988)):
        save(f"note{i}", tone(0.4, freq, 0.2))
    save("party", party_song())
