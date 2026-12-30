#!/usr/bin/env python3
"""Paints OldGenCraft 1.9-extension textures: purpur set, shulker box,
shulker shell/bullet icons and the shulker mob skin."""
import random
from PIL import Image

random.seed(1)

TERRAIN = "data/images/terrain.png"
GUI     = "data/images/gui/gui_blocks.png"
MOB     = "data/images/mob/shulker.png"

def cell_origin(idx):
    return (idx % 16) * 16, (idx // 16) * 16

def noise(base, spread=8):
    return tuple(max(0, min(255, c + random.randint(-spread, spread))) for c in base)

def fill_noise(px, box, base, spread=8):
    x0, y0, x1, y1 = box
    for y in range(y0, y1):
        for x in range(x0, x1):
            px[x, y] = (*noise(base, spread), 255)

def paint_terrain():
    im = Image.open(TERRAIN).convert("RGBA")
    px = im.load()

    # TEX_purpur = 253 : pale lavender block
    x0, y0 = cell_origin(253)
    fill_noise(px, (x0, y0, x0 + 16, y0 + 16), (188, 158, 214), 9)
    for i in range(16):
        px[x0 + i, y0] = px[x0 + i, y0 + 15] = (*noise((150, 118, 178), 6), 255)
        px[x0, y0 + i] = px[x0 + 15, y0 + i] = (*noise((150, 118, 178), 6), 255)

    # TEX_purpur_top = 254 : lighter end-grain
    x0, y0 = cell_origin(254)
    fill_noise(px, (x0, y0, x0 + 16, y0 + 16), (205, 180, 228), 7)
    for i in range(2, 14, 3):
        for j in range(2, 14, 3):
            px[x0 + i, y0 + j] = (*noise((170, 135, 200), 6), 255)

    # TEX_purpur_pillar = 255 : vertical stripes
    x0, y0 = cell_origin(255)
    for x in range(16):
        band = (x // 4) % 2 == 0
        base = (196, 168, 220) if band else (168, 132, 198)
        for y in range(16):
            px[x0 + x, y0 + y] = (*noise(base, 6), 255)
    for y in (0, 15):
        for x in range(16):
            px[x0 + x, y0 + y] = (*noise((150, 118, 178), 6), 255)

    # TEX_shulkerBox = 250 : purple box with lid seam
    x0, y0 = cell_origin(250)
    fill_noise(px, (x0, y0, x0 + 16, y0 + 16), (158, 92, 178), 8)
    for x in range(16):
        for y in range(4):
            px[x0 + x, y0 + y] = (*noise((196, 140, 210), 7), 255)
    for x in range(16):
        px[x0 + x, y0 + 4] = (*noise((110, 60, 135), 6), 255)
        px[x0 + x, y0 + 15] = (*noise((110, 60, 135), 6), 255)

    im.save(TERRAIN)

def flat_cell(idx):
    return (idx & 31) * 16, (16 + (idx >> 5)) * 16

def paint_icons():
    im = Image.open(GUI).convert("RGBA")
    px = im.load()

    # cell 340 : shulker shell - purple spiral shell
    x0, y0 = flat_cell(340)
    for y in range(16):
        for x in range(16):
            px[x0 + x, y0 + y] = (0, 0, 0, 0)
    shell = [(8, 3), (9, 3), (10, 3), (7, 4), (8, 4), (9, 4), (10, 4), (11, 4),
             (6, 5), (7, 5), (8, 5), (9, 5), (10, 5), (11, 5), (12, 5),
             (5, 6), (6, 6), (7, 6), (8, 6), (9, 6), (10, 6), (11, 6), (12, 6), (13, 6),
             (5, 7), (6, 7), (7, 7), (8, 7), (9, 7), (10, 7), (11, 7), (12, 7), (13, 7),
             (6, 8), (7, 8), (8, 8), (9, 8), (10, 8), (11, 8), (12, 8),
             (7, 9), (8, 9), (9, 9), (10, 9), (11, 9),
             (8, 10), (9, 10), (10, 10)]
    for (x, y) in shell:
        shade = 200 if (x + y) % 3 else 160
        px[x0 + x, y0 + y] = (140 + shade // 4, 80 + shade // 6, 190 + shade // 5, 255)
    for (x, y) in [(8, 4), (9, 5), (10, 6), (9, 7), (10, 8)]:
        px[x0 + x, y0 + y] = (105, 55, 155, 255)

    # cell 341 : shulker bullet - small purple orb with highlight
    x0, y0 = flat_cell(341)
    for y in range(16):
        for x in range(16):
            px[x0 + x, y0 + y] = (0, 0, 0, 0)
    for y in range(16):
        for x in range(16):
            dx, dy = x - 8, y - 8
            if dx * dx + dy * dy <= 36:
                edge = dx * dx + dy * dy > 20
                px[x0 + x, y0 + y] = ((110 if edge else 165), (60 if edge else 105),
                                      (140 if edge else 195), 255)
    for (x, y) in [(6, 6), (7, 5), (6, 7)]:
        px[x0 + x, y0 + y] = (220, 190, 240, 255)

    im.save(GUI)

def paint_mob():
    im = Image.new("RGBA", (64, 32), (0, 0, 0, 0))
    px = im.load()
    # top half: body purple, bottom half: lid lighter purple
    for y in range(16):
        for x in range(64):
            px[x, y] = (*noise((158, 92, 178), 7), 255)
    for y in range(16, 32):
        for x in range(64):
            px[x, y] = (*noise((185, 125, 205), 7), 255)
    # lid seam shading on body bottom rows
    for x in range(64):
        px[x, 14] = (*noise((120, 66, 145), 6), 255)
        px[x, 15] = (*noise((120, 66, 145), 6), 255)
    im.save(MOB)

if __name__ == "__main__":
    paint_terrain()
    paint_icons()
    paint_mob()
    print("shulker assets painted")
