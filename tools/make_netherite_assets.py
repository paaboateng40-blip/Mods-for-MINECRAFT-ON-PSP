#!/usr/bin/env python3
"""Paints Ancient Debris / Netherite Block terrain cells and netherite
item icons (tools, armor, scrap, ingot, shield) into the game atlases."""
import random
from PIL import Image

TERRAIN = "data/images/terrain.png"
GUI     = "data/images/gui/gui_blocks.png"

def tcell(idx):
    return (idx % 16) * 16, (idx // 16) * 16

def gcell(idx):
    return (idx & 31) * 16, (16 + (idx >> 5)) * 16

def noise(base, spread=8):
    return tuple(max(0, min(255, c + random.randint(-spread, spread))) for c in base)

def paint_terrain():
    im = Image.open(TERRAIN).convert("RGBA")
    px = im.load()
    random.seed(1337)

    def debris(idx, top):
        x0, y0 = tcell(idx)
        for y in range(16):
            for x in range(16):
                if top:
                    c = noise((38, 30, 26), 7)
                else:
                    c = noise((52, 40, 34), 9)
                # rusty orange flecks
                if random.random() < 0.10:
                    c = noise((150, 80, 30), 20)
                if random.random() < 0.04:
                    c = noise((190, 110, 40), 15)
                px[x0 + x, y0 + y] = (*c, 255)
        # cracks
        for _ in range(5):
            cx, cy = random.randint(2, 13), random.randint(2, 13)
            for _ in range(random.randint(2, 5)):
                px[x0 + cx, y0 + cy] = (*noise((25, 20, 18), 4), 255)
                cx = max(0, min(15, cx + random.choice((-1, 0, 1))))
                cy = max(0, min(15, cy + random.choice((-1, 0, 1))))

    debris(140, False)   # side
    debris(222, True)    # top
    debris(223, False)   # bottom (darker)

    # cell 239 : netherite block - dark grey with lighter border
    x0, y0 = tcell(239)
    for y in range(16):
        for x in range(16):
            edge = x in (0, 15) or y in (0, 15)
            inner = 2 <= x <= 13 and 2 <= y <= 13
            if edge:
                c = noise((16, 14, 20), 3)
            elif inner:
                c = noise((38, 34, 48), 5)
            else:
                c = noise((28, 25, 36), 4)
            px[x0 + x, y0 + y] = (*c, 255)
    # rivets
    for (x, y) in [(3, 3), (12, 3), (3, 12), (12, 12)]:
        px[x0 + x, y0 + y] = (90, 80, 120, 255)

    im.save(TERRAIN)

def copy_cell_tinted(src_im, src_idx, dst_im, dst_idx, tint):
    """Copy a 16x16 cell, multiply RGB by tint, paste into dst."""
    sx0, sy0 = gcell(src_idx)
    dx0, dy0 = gcell(dst_idx)
    for y in range(16):
        for x in range(16):
            r, g, b, a = src_im.getpixel((sx0 + x, sy0 + y))
            if a == 0:
                continue
            dst_im.putpixel((dx0 + x, dy0 + y),
                            (min(255, int(r * tint[0])),
                             min(255, int(g * tint[1])),
                             min(255, int(b * tint[2])), a))

def paint_icons():
    im = Image.open(GUI).convert("RGBA")
    px = im.load()

    # diamond tool/armor sprite cells (resolved via kItemIcon)
    DIAMOND = {"sword": 288, "shovel": 214, "pickaxe": 291,
               "hatchet": 233, "hoe": 228,
               "helmet": 6, "chestplate": 137, "leggings": 203, "boots": 209}
    # netherite = dark desaturated copy with purple cast
    TINT = (0.42, 0.40, 0.62)
    DST = {"sword": 400, "shovel": 401, "pickaxe": 402, "hatchet": 403, "hoe": 404,
           "helmet": 405, "chestplate": 406, "leggings": 407, "boots": 408}
    for name, dst in DST.items():
        x0, y0 = gcell(dst)
        for y in range(16):
            for x in range(16):
                px[x0 + x, y0 + y] = (0, 0, 0, 0)
        copy_cell_tinted(im, DIAMOND[name], im, dst, TINT)

    # cell 409 : netherite scrap - three dark chunks
    x0, y0 = gcell(409)
    for y in range(16):
        for x in range(16):
            px[x0 + x, y0 + y] = (0, 0, 0, 0)
    chunks = [(3, 9, 5, 4), (8, 11, 5, 3), (5, 4, 4, 4)]
    for (cx, cy, w, h) in chunks:
        for y in range(cy, cy + h):
            for x in range(cx, cx + w):
                c = noise((70, 62, 95), 10)
                px[x0 + x, y0 + y] = (*c, 255)
        px[x0 + cx, y0 + cy] = (140, 125, 180, 255)

    # cell 410 : netherite ingot - dark bar with purple sheen
    x0, y0 = gcell(410)
    for y in range(16):
        for x in range(16):
            px[x0 + x, y0 + y] = (0, 0, 0, 0)
    for y in range(5, 12):
        for x in range(3, 14):
            edge = y in (5, 11) or x in (3, 13)
            c = noise((45, 40, 60) if edge else (85, 75, 120), 8)
            px[x0 + x, y0 + y] = (*c, 255)
    for x in range(4, 13):
        px[x0 + x, y0 + 6] = noise((120, 105, 170), 10) + (255,)

    # cell 411 : shield - kite shape, wood frame + dark boss
    x0, y0 = gcell(411)
    for y in range(16):
        for x in range(16):
            px[x0 + x, y0 + y] = (0, 0, 0, 0)
    shape = [(6,1),(7,1),(8,1),(9,1),
             (5,2),(6,2),(7,2),(8,2),(9,2),(10,2),
             (4,3),(5,3),(6,3),(7,3),(8,3),(9,3),(10,3),(11,3),
             (4,4),(5,4),(6,4),(7,4),(8,4),(9,4),(10,4),(11,4),
             (3,5),(4,5),(5,5),(6,5),(7,5),(8,5),(9,5),(10,5),(11,5),(12,5),
             (3,6),(4,6),(5,6),(6,6),(7,6),(8,6),(9,6),(10,6),(11,6),(12,6),
             (3,7),(4,7),(5,7),(6,7),(7,7),(8,7),(9,7),(10,7),(11,7),(12,7),
             (4,8),(5,8),(6,8),(7,8),(8,8),(9,8),(10,8),(11,8),
             (5,9),(6,9),(7,9),(8,9),(9,9),(10,9),(11,9),
             (6,10),(7,10),(8,10),(9,10),
             (7,11),(8,11),(9,11),
             (8,12)]
    for (x, y) in shape:
        c = noise((140, 100, 55), 10)
        px[x0 + x, y0 + y] = (*c, 255)
    # metal rim + boss
    for (x, y) in [(7,2),(8,2),(6,3),(9,3),(5,4),(10,4),(4,5),(11,5),
                   (3,6),(12,6),(4,7),(11,7),(5,8),(10,8),(6,9),(9,9),
                   (7,10),(8,10),(7,11),(8,11),(8,12)]:
        px[x0 + x, y0 + y] = noise((70, 62, 95), 8) + (255,)
    for (x, y) in [(7,6),(8,6),(7,7),(8,7)]:
        px[x0 + x, y0 + y] = noise((150, 135, 200), 8) + (255,)

    im.save(GUI)

if __name__ == "__main__":
    paint_terrain()
    paint_icons()
    print("netherite assets painted")
