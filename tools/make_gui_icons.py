"""Paints inventory icons into data/images/gui/gui_blocks.png (512x512 atlas,
flatIconCell space: sx=(i&31)*16, sy=(16+(i>>5))*16) from minecraft-assets-26.4.1."""
import os, random
from PIL import Image

ASSETS = os.path.join(os.path.dirname(__file__), '..', '..', 'minecraft-assets-26.4.1', 'assets', 'minecraft', 'textures')
GUI = 'data/images/gui/gui_blocks.png'

def cell(i):
    return (i & 31) * 16, (16 + (i >> 5)) * 16

def put(im, idx, src, box=None):
    x, y = cell(idx)
    s = Image.open(src).convert('RGBA')
    if box: s = s.crop(box)
    s = s.resize((16, 16), Image.NEAREST)
    # clear cell first
    for yy in range(16):
        for xx in range(16):
            im.putpixel((x + xx, y + yy), (0, 0, 0, 0))
    im.paste(s, (x, y), s)

def main():
    im = Image.open(GUI).convert('RGBA')
    I, B = 'item', 'block'
    put(im, 412, f'{ASSETS}/{I}/elytra.png')
    put(im, 414, f'{ASSETS}/{I}/chorus_fruit.png')
    put(im, 415, f'{ASSETS}/{I}/popped_chorus_fruit.png')
    put(im, 416, f'{ASSETS}/{I}/lingering_potion.png')
    put(im, 417, f'{ASSETS}/{I}/dragon_breath.png')
    put(im, 418, f'{ASSETS}/{B}/purpur_block.png')
    put(im, 419, f'{ASSETS}/{B}/purpur_pillar_top.png')
    put(im, 420, f'{ASSETS}/{B}/purpur_block.png')
    put(im, 421, f'{ASSETS}/{B}/purpur_block.png')
    put(im, 422, f'{ASSETS}/{B}/shulker_box.png')
    put(im, 423, f'{ASSETS}/{B}/ancient_debris_side.png')
    put(im, 424, f'{ASSETS}/{B}/netherite_block.png')
    put(im, 425, f'{ASSETS}/{B}/end_rod.png')
    put(im, 426, f'{ASSETS}/{B}/chorus_plant.png')
    put(im, 427, f'{ASSETS}/{B}/chorus_flower.png')
    put(im, 429, f'{ASSETS}/{I}/beetroot.png')
    put(im, 430, f'{ASSETS}/{I}/beetroot_seeds.png')
    put(im, 431, f'{ASSETS}/{I}/beetroot_soup.png')
    # 413 : shulker bullet - small purple orb
    x, y = cell(413)
    for yy in range(16):
        for xx in range(16):
            im.putpixel((x + xx, y + yy), (0, 0, 0, 0))
    for yy in range(4, 13):
        for xx in range(4, 13):
            d = ((xx - 8) ** 2 + (yy - 8) ** 2) ** 0.5
            if d < 5:
                shade = int(200 - d * 18)
                im.putpixel((x + xx, y + yy), (shade // 2, shade // 4, shade, 255))
    im.save(GUI)
    print('done')

if __name__ == '__main__':
    main()
