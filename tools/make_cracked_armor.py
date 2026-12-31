"""Regenerates netherite armor textures darker (black-purple) and creates 16
cracked dye-color variants netherite_d<colorIdx>_1/2.png (colorIdx = Sheep::COLOR index)."""
import random
from PIL import Image

SHEEP = [  # Sheep::COLOR[16][3] as 0-255 rgb
    (255,255,255),(217,128,51),(179,77,217),(102,153,217),(230,230,51),
    (128,204,26),(242,128,166),(77,77,77),(153,153,153),(77,128,166),
    (128,64,179),(51,77,179),(102,77,51),(102,128,51),(153,51,51),(26,26,26),
]

def darken(im, f=0.55, purple=0.18):
    """Darken toward black-purple."""
    out = im.copy()
    px = out.load()
    w,h = out.size
    for y in range(h):
        for x in range(w):
            r,g,b,a = px[x,y]
            if a == 0: continue
            r = int(r*f); g = int(g*f*0.9); b = int(min(255, b*f + 40*purple))
            px[x,y] = (r,g,b,a)
    return out

def cracks(im, color, seed, density=0.16):
    """Overlay random walk crack lines in dye color."""
    random.seed(seed)
    out = im.copy()
    px = out.load()
    w,h = out.size
    n = int(w*h*density/8)
    for _ in range(n):
        x = random.randrange(w); y = random.randrange(h)
        dx = random.choice([-1,0,1]); dy = random.choice([-1,0,1])
        for _ in range(random.randrange(3,9)):
            if 0 <= x < w and 0 <= y < h:
                r,g,b,a = px[x,y]
                if a:
                    # blend dye color over base
                    px[x,y] = (int(color[0]*0.7+r*0.3), int(color[1]*0.7+g*0.3), int(color[2]*0.7+b*0.3), a)
            x += dx + random.choice([-1,0,1])*0.3; y += dy + random.choice([-1,0,1])*0.3
            if random.random() < 0.25: break
    return out

for f in (1, 2):
    base = Image.open(f'data/images/armor/netherite_{f}.png').convert('RGBA')
    dark = darken(base)
    dark.save(f'data/images/armor/netherite_{f}.png')
    for ci, col in enumerate(SHEEP):
        v = cracks(dark, col, seed=1000+ci*17+f)
        v.save(f'data/images/armor/netherite_d{ci}_{f}.png')
print('done')
