"""Paints terrain cells 47 (end_rod side) and 207 (chorus_plant) into data/images/terrain.png,
plus item icons for chorus fruit / popped chorus fruit / lingering potion / dragon's breath
into data/images/gui/items.png, then regenerates mipmaps. Source: minecraft-assets-26.4.1."""
import os
from PIL import Image

ASSETS = os.path.join(os.path.dirname(__file__), '..', '..', 'minecraft-assets-26.4.1', 'assets', 'minecraft', 'textures')
DATA = os.path.join(os.path.dirname(__file__), '..', 'data', 'images')

def cell_xy(idx):
    return (idx % 16) * 16, (idx // 16) * 16

def paste_cell(atlas, src_path, idx, tile_id=None):
    im = Image.open(src_path).convert('RGBA')
    if tile_id is not None:
        w, h = im.size
        tw, th = w // tile_id, h // tile_id
        im = im.crop((0, 0, tw, th))
    x, y = cell_xy(idx)
    atlas.paste(im.resize((16, 16), Image.NEAREST), (x, y))

def main():
    terr = Image.open(os.path.join(DATA, 'terrain.png')).convert('RGBA')
    paste_cell(terr, os.path.join(ASSETS, 'block', 'end_rod.png'), 47)
    paste_cell(terr, os.path.join(ASSETS, 'block', 'chorus_plant.png'), 207)
    terr.save(os.path.join(DATA, 'terrain.png'))

    items = Image.open(os.path.join(DATA, 'gui', 'items.png')).convert('RGBA')
    # icons at cells 165-168 (ic(5,10)..ic(8,10))
    for cell, name in [(165, 'chorus_fruit'), (166, 'popped_chorus_fruit'),
                       (167, 'lingering_potion'), (168, 'dragon_breath')]:
        paste_cell(items, os.path.join(ASSETS, 'item', name + '.png'), cell)
    items.save(os.path.join(DATA, 'gui', 'items.png'))

    # mipmaps
    for lvl in (2, 3):
        m = terr.resize((256 >> lvl, 256 >> lvl), Image.BILINEAR)
        m.save(os.path.join(DATA, 'terrainMipMapLevel%d.png' % lvl))
    print('done')

if __name__ == '__main__':
    main()
