#!/usr/bin/env python3
"""Imports official Minecraft 26.4.1 textures into OldGenCraft's atlases.

Copies 16x16 block/item textures from the modern asset pack into the
terrain.png cells and gui_blocks.png icon cells used by the 1.9+ extension
content, then regenerates the terrain mipmaps."""
import os
from PIL import Image

SRC = os.path.join(os.path.dirname(__file__), "..", "..",
                   "minecraft-assets-26.4.1", "assets", "minecraft", "textures")
GAME = os.path.join(os.path.dirname(__file__), "..", "data", "images")

def tcell(idx):
    return (idx % 16) * 16, (idx // 16) * 16

def gcell(idx):
    return (idx & 31) * 16, (16 + (idx >> 5)) * 16

def load(rel):
    im = Image.open(os.path.join(SRC, rel)).convert("RGBA")
    assert im.size == (16, 16), "%s is %s" % (rel, im.size)
    return im

def blit(dst, didx, src):
    dx, dy = (tcell(didx) if dst is terrain else gcell(didx))
    for y in range(16):
        for x in range(16):
            dst.putpixel((dx + x, dy + y), src.getpixel((x, y)))

terrain = Image.open(os.path.join(GAME, "terrain.png")).convert("RGBA")
gui     = Image.open(os.path.join(GAME, "gui", "gui_blocks.png")).convert("RGBA")

# --- terrain cells ---
terrain_blits = {
    253: "block/purpur_block.png",
    254: "block/purpur_pillar_top.png",
    255: "block/purpur_pillar_side.png",
    140: "block/ancient_debris_side.png",
    222: "block/ancient_debris_top.png",
    223: "block/ancient_debris_top.png",
    239: "block/netherite_block.png",
    250: "block/shulker_box.png",
}
for idx, rel in terrain_blits.items():
    blit(terrain, idx, load(rel))
terrain.save(os.path.join(GAME, "terrain.png"))

# --- gui icon cells (400-411 netherite set, 337 elytra, 340 shulker shell) ---
gui_blits = {
    400: "item/netherite_sword.png",
    401: "item/netherite_shovel.png",
    402: "item/netherite_pickaxe.png",
    403: "item/netherite_axe.png",
    404: "item/netherite_hoe.png",
    405: "item/netherite_helmet.png",
    406: "item/netherite_chestplate.png",
    407: "item/netherite_leggings.png",
    408: "item/netherite_boots.png",
    409: "item/netherite_scrap.png",
    410: "item/netherite_ingot.png",
    337: "item/elytra.png",
    340: "item/shulker_shell.png",
}
for idx, rel in gui_blits.items():
    blit(gui, idx, load(rel))
gui.save(os.path.join(GAME, "gui", "gui_blocks.png"))

# --- regenerate terrain mipmaps ---
for lvl, size in [(2, 128), (3, 64)]:
    terrain.resize((size, size), Image.BILINEAR).save(
        os.path.join(GAME, "terrainMipMapLevel%d.png" % lvl))

print("imported %d terrain + %d icon cells, mipmaps regenerated" %
      (len(terrain_blits), len(gui_blits)))
