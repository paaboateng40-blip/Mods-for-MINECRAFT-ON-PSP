from PIL import Image, ImageDraw

# ---------- phantom.png (64x32) ----------
# Official-ish palette: pale blue-grey body, lighter wing membranes, dark beak, pale horns
W, H = 64, 32
im = Image.new("RGBA", (W, H), (0, 0, 0, 0))
px = im.load()

def fill(x0, y0, x1, y1, c):
    for y in range(max(0, y0), min(H, y1)):
        for x in range(max(0, x0), min(W, x1)):
            px[x, y] = c + (255,)

def fill_a(x0, y0, x1, y1, c, a=255):
    for y in range(max(0, y0), min(H, y1)):
        for x in range(max(0, x0), min(W, x1)):
            px[x, y] = c + (a,)

BODY   = (154, 163, 178)
BODY_D = (128, 137, 152)
BODY_L = (176, 184, 198)
HEAD   = (168, 176, 190)
HEAD_L = (188, 195, 208)
HEAD_D = (140, 149, 165)
WING   = (198, 206, 220)
WING_L = (216, 223, 235)
WING_D = (168, 177, 192)
WING_E = (120, 130, 146)
BEAK   = (86, 92, 110)
BEAK_L = (140, 147, 163)
HORN   = (222, 227, 236)
EYE    = (38, 42, 54)
TAIL_C = (146, 155, 170)

# 1) wings first (they sit "behind" head/body in texture space)
# wing membrane effective region: u[8,40], v[8,16]
fill(8, 8, 40, 16, WING)
# membrane shading: top rows lighter, bottom edge darker
for x in range(8, 40):
    px[x, 8] = WING_L + (255,)
    px[x, 15] = WING_D + (255,)
# span-wise darker stripes (finger ribs)
for sx in (12, 20, 28, 36):
    for y in range(9, 15):
        px[sx, y] = WING_D + (255,)
        px[sx + 1, y] = WING_D + (255,)
# wing leading edge (thin, at u 8-9 and tip u 38-39)
for y in range(8, 16):
    px[8, y] = WING_E + (255,)
    px[39, y] = WING_E + (255,)
# wing thin edge faces v[16,20]: sampled u in [0,16] and [32,63]
fill(0, 16, 16, 20, WING_E)
fill(32, 16, 64, 20, WING_E)
# right-edge sliver u[16,32] v[16,20] isn't sampled by wings; leave for body

# 2) body top/bottom strip u[14,20] v[8,16] (mostly hidden under wings)
fill(14, 8, 20, 16, BODY_L)

# 3) body side faces v[16,26]
fill(0, 20, 28, 26, BODY)      # front/back/left/right base
fill(0, 16, 8, 20, BODY_L)     # upper sides lighter (under wing edge zone)
fill(14, 16, 22, 20, BODY_L)
fill(22, 16, 28, 20, BODY_L)
fill(0, 24, 28, 26, BODY_D)    # belly shading bottom rows

# 4) head: regions computed for tx0 ty0 w10 h8 d8
# top/bottom strip u[18,28] v[0,8]
fill(18, 0, 28, 8, HEAD_L)
fill(18, 6, 28, 8, HEAD)
# front u[8,18] v[8,16]
fill(8, 8, 18, 16, HEAD)
fill(8, 8, 18, 10, HEAD_L)
# eyes: two 2x2 dark spots
for ex in (11, 15):
    for ey in (10, 11):
        px[ex, ey] = EYE + (255,)
        px[ex + 1, ey] = EYE + (255,)
# back u[26,36] v[8,16]
fill(26, 8, 36, 16, HEAD_D)
# left u[0,8] v[8,16]
fill(0, 8, 8, 16, HEAD_D)
# right u[18,26] v[8,16]
fill(18, 8, 26, 16, HEAD)

# 5) beak tx16 ty0 w4 h4 d3
fill(23, 0, 27, 3, BEAK_L)     # top
fill(16, 3, 19, 7, BEAK_L)     # left
fill(23, 3, 26, 7, BEAK_L)     # right
fill(19, 3, 23, 7, BEAK)       # front
fill(27, 3, 31, 7, BEAK)       # back

# 6) horns tx32 ty0 w2 h3 d2 -> light
fill(32, 0, 40, 5, HORN)

# 7) tail tx0 ty20 w2 h6 d3
fill(5, 20, 7, 23, TAIL_C)     # top
fill(0, 23, 3, 29, TAIL_C)     # left
fill(3, 23, 5, 29, TAIL_C)     # front
fill(5, 23, 8, 29, TAIL_C)     # right
fill(5, 23, 7, 29, TAIL_C)     # back
fill(0, 27, 8, 29, BODY_D)     # tail tip darker

im.save("data/images/mob/phantom.png")
print("phantom.png written", im.size)

# ---------- elytra icon: gui_blocks.png cell 337 at (272,416), 16x16 ----------
g = Image.open("data/images/gui/gui_blocks.png").convert("RGBA")
icon = Image.new("RGBA", (16, 16), (0, 0, 0, 0))
d = ImageDraw.Draw(icon)

# Elytra wing: swept shape from top-left shoulder to bottom-right tip,
# official look = pale grey wing with darker trailing edge and purple-ish tint
wing = [(2, 1), (13, 3), (14, 8), (12, 13), (7, 14), (3, 11), (1, 6)]
d.polygon(wing, fill=(168, 172, 190, 255))          # main wing body
d.polygon([(2, 1), (13, 3), (11, 6), (4, 4)], fill=(205, 208, 224, 255))  # highlight
# feather notches along trailing edge
d.line([(12, 13), (7, 14), (3, 11)], fill=(110, 114, 140, 255), width=1)
d.line([(13, 3), (14, 8), (12, 13)], fill=(110, 114, 140, 255), width=1)
d.line([(2, 1), (1, 6), (3, 11)], fill=(120, 124, 148, 255), width=1)
# purple-grey accent near shoulder
d.point([(3, 2), (4, 3), (5, 3)], fill=(140, 120, 190, 255))
d.point([(4, 2)], fill=(140, 120, 190, 255))

g.paste(icon, (272, 416), icon)
g.save("data/images/gui/gui_blocks.png")
print("gui_blocks.png elytra icon updated")
