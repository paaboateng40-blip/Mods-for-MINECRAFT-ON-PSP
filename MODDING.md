# Modding OldGenCraft

OldGenCraft is a PSP-native C/C++ port of Minecraft (Java Beta/Alpha-era engine,
console-edition content). This guide tells you exactly where to hook in new
items, blocks, entities, recipes, textures, and names — and how to rebuild.

---

## 1. Build environment

- **OS:** Windows (MSYS2 + PSPSDK)
- **PSP SDK:** `C:\pspdev` (pspsdk), toolchain in `C:\pspdev\bin`
- **Compiler:** `psp-gcc` (via `make`)
- **Python + Pillow:** used for texture/icon generation (`tools/*.py`)

### Build commands

```bash
# from repo root, in MSYS2/Git-Bash:
PATH="/c/pspdev/bin:$PATH" /c/msys64/usr/bin/make.exe PSPSDK=C:/pspdev/psp/sdk
```

Output: `EBOOT.PBP` + `mcpsp-menu.prx` in the repo root. `data/` (textures,
sounds) must sit next to `EBOOT.PBP`.

Sources are listed in `sources.mk`. If you add a `.cpp`, add it there.

---

## 2. Project layout (what matters for modding)

```
src/
  world/
    item/
      item.h / item.cpp        <- item ID enum + Item registration
      armor_item.*             <- armor materials & ArmorItem class
      crafting/recipes.cpp     <- ALL crafting recipes
      creative_items.cpp       <- creative-inventory tab contents
      use_description_ids.cpp  <- item NAME string-id tables (2 arrays!)
    block/                      <- block/tile classes & registration
    entity/                     <- entity logic (throwable, etc.)
    level/                      <- world gen, chunks
  client/
    renderer/entity/            <- entity renderers + armor textures
    renderer/tileentity/        <- block-entity renderers (chests etc.)
    gui/strings.cpp/.h          <- translatable name strings
    gamemode/gamemode.cpp       <- input: throwing, using items
    renderer/item_model.*       <- held-item rendering
data/
  images/
    gui/gui_blocks.png          <- THE item/block icon atlas (512x512)
    terrain.png                 <- block texture atlas
    terrainMipMapLevel2/3.png   <- mipmaps (REGENERATE after editing terrain!)
    armor/<mat>_<layer>.png     <- armor textures (64x32 RGBA)
    item/                       <- official-style item textures (source)
    mob/                        <- mob textures
  sound/                        <- .wav/.ogg + sound defs
tools/                          <- python asset-generation scripts
```

---

## 3. Adding a new ITEM (checklist)

1. **ID** — add `ITEM_MY_ITEM = <free id>` to `src/world/item/item.h`
   (currently used up to ~483; keep < 512).
2. **Register** — in `src/world/item/item.cpp`:
   `new SimpleItem(ITEM_MY_ITEM, iconCell, maxStack);`
   For tools/armor/food use the matching subclass (`ArmorItem`,
   `FoodItem`, `ToolItem`, `Throwable`-style items).
3. **Name** — add `IDS_ITEM_MY_ITEM_NAME` to `src/client/gui/strings.h`,
   the string text to `src/client/gui/strings.cpp`, and the ID to BOTH
   arrays in `src/world/item/use_description_ids.cpp`
   (`g_itemDescriptionIds` and `g_itemUseDescriptionIds`, indexed `id-256`).
4. **Icon** — paint a 16x16 sprite into a free cell of
   `data/images/gui/gui_blocks.png` (see §5) and set `kItemIcon[id-256]`
   in `src/gpu/item_icons.h` to that cell number.
5. **Creative tab** — add `E(ITEM_MY_ITEM)` in `creative_items.cpp`.
6. **Recipe** — add to `recipes.cpp` (`addShapedRecipe`/`addShapelessRecipe`).
7. **Behavior** — if throwable/usable, wire input in `gamemode.cpp`
   (see how `ITEM_WIND_CHARGE` / `ITEM_ENDER_PEARL` are handled) and, for
   projectiles, add an `EntityTypes::Id` + `entity_factory.cpp` case +
   renderer id in `entity_renderer_id.h`.

## 4. Adding a new BLOCK (checklist)

1. `BLOCK_MY_BLOCK = <id>` in the block enum; tile class in `src/world/block/`.
2. Register tile in the tile table; implement `getTexture`, `getRenderLayer`,
   `onPlace`/`onRemove`/`entityInside` as needed.
3. **Texture** — paint into `data/images/terrain.png`, then REGENERATE
   `terrainMipMapLevel2.png` and `terrainMipMapLevel3.png` from it
   (see `tools/` mipmap script) or distant terrain will sample stale texels.
4. **Name** — block name strings live in the tile description-id tables
   (same `use_description_ids.cpp` file, tile section).
5. **Icon** — add to `kGuiBlockIcons` in `src/gpu/gui_block_icons.h`
   (value ≥128 means "flat icon cell" minus 128 → use cell+128).
6. **Creative tab** — `EB(<id>)` entries in `creative_items.cpp`.

## 5. Icon atlas cheat-sheet

- `gui_blocks.png` is 512x512 = 1024 cells of 16x16 (32 per row).
- `flatIconCell(i)` → `x=(i&31)*16`, `y=(16+(i>>5))*16`.
- `kItemIcon[itemId-256]` = cell index for inventory icons.
- For 32x32 block sprites, `kGuiBlockIcons` values <128 are sprite ids;
  values ≥128 map to `flatIconCell(value-128)`.
- Audit blanks: iterate every referenced cell and check alpha — a `-1` or
  empty cell = invisible item.

## 6. Armor

- Materials in `armor_item.cpp` (`ArmorMaterial` + `ArmorItem::X`).
- Texture lookup in `player_model.cpp::armorTexture(mat,file)` — the `nm[8]`
  name table maps material→`data/images/armor/<name>_<1|2>.png`.
- Renderer special-cases: `mat = (id-298)/4` then overrides for
  NETHERITE(6)/LAPIS(7) by `getMaterial()` — add yours the same way.
- Repair material: `ArmorMaterial::getTierItemId()`.
- Dyed/cracked variants: `netherite_d<color>_<layer>.png` + `customColor`
  on the `ItemInstance` (see `nearestDyeColor`, surround-dye recipes,
  `itemLayers` crack overlay in inventory icons).

## 7. Official 26.4.1 assets

`Devin Work/minecraft-assets-26.4.1/assets/minecraft/textures/` has modern
per-file textures (items, blocks, entity equipment). To use one:
- item icon → resize to 16x16, paste into `gui_blocks.png` cell
- block texture → paste into `terrain.png` cell (+ regenerate mipmaps)
- armor → 64x32 RGBA into `data/images/armor/`

## 8. Rules of thumb

- Item IDs and block IDs are `short`; keep tables in bounds
  (`g_itemDescriptionIds[256]`, icon tables 256 entries).
- `data/` and `EBOOT.PBP` are gitignored — commit code + `data/images` only.
- After ANY `terrain.png` edit, regenerate BOTH mipmaps.
- Verify in PPSSPP: launch `EBOOT.PBP` with `PARAM.SFO` + `data/` together.

See `RECIPES.txt` for the full custom-recipe list and `WORK_PROGRESS.md`
for the feature history.
