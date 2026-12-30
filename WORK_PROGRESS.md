# OldGenCraft Feature Patches — Work Progress

_Last updated: TASK 2 COMPLETE (1.9 features built into EBOOT.PBP + shulker_patch.diff)_

## TASK 1 (Elytra patch) — COMPLETE
- EBOOT.PBP built, elytra_patch.diff generated, README updated, PPSSPP verified booting.
- Sky Phantom fidelity pass also done (larger official-like model, night-only spawns,
  swoop contact damage, Elytra durability 432→1024, wing icon). tools/make_phantom_assets.py.

## TASK 2 (1.9 features) — COMPLETE
Implemented: Purpur block/pillar/slab(+double)/stairs (blocks 245-249);
Shulker Box block (250, ChestTile subclass → TE_CHEST inventory, spills on break);
Shulker Shell item (460) + hidden Shulker Bullet sprite item (461);
Levitation MobEffect (id 21) + gravity override in Mob::travel + fall-damage
immunity in Mob::/Player::causeFallDamage + HUD icon (reuses jump icon cell);
Shulker mob (entity 91, Monster-less Mob subclass, attach-to-block AI, lid peek
0-16, homing Shulker Bullet entity 92, HP30, armor 20, drops 1-2 shells);
Mini End City in gen_end_decorate.cpp (odds 110, dist>100 chunks², purpur tower,
chest w/ 2 shells + diamond, 1 shulker); recipes + creative tab + spawn egg
(colors case 91); textures via tools/make_shulker_assets.py (terrain cells
250/253/254/255, gui_blocks cells 340/341, mob/shulker.png 64x32).
Files added: monster/shulker.{h,cpp}, monster/shulker_bullet.{h,cpp},
renderer/entity/shulker_renderer.{h,cpp}, tools/make_shulker_assets.py.
Build: clean, EBOOT.PBP 5.49MB. Diff: shulker_patch.diff (44 files, +1180).
README section "Minecraft 1.9-inspired content" added.

### Reference points discovered for TASK 1 (reuse patterns)
- New mob pattern: sky_phantom.{h,cpp} + sky_phantom_renderer + registrations in
  entity_types.h (IdSkyPhantom=44), mob_category.h, mob_factory.cpp, entity_factory.cpp,
  entity_renderer_id.h, entity_render_dispatcher.cpp, mob_spawner.cpp, spawn_egg_colors.h,
  creative_items.cpp, sources.mk.
- End structure gen: gen_end_decorate.cpp endPostProcessPhase() + endShipPlace() pattern
  (gen::genSet, placement-new ChestTileEntity + g_level.setTileEntity + container.setItem).
- Item registration: item.h enum, item.cpp initItems, item_icons.h kItemIcon, gui_blocks.png cells.
- Effects: src/world/effect/mob_effect.* — need to check for existing effect ids/free slots.
- Blocks: src/world/level/tile/ — need to find block id ranges, Tile registry, stairs/slab/pillar patterns.

### TODO for TASK 2
1. Explore block/tile registry + find free tile IDs + texture cells.
2. Add Purpur block + pillar + slab + stairs.
3. Add Shulker Shell item + Shulker Box item/block/container tile entity.
4. Add Levitation MobEffect.
5. Add Shulker entity + renderer + registrations.
6. Add Shulker Bullet projectile entity.
7. Mini End City gen in gen_end_decorate.cpp.
8. Crafting recipe for Shulker Box (2 shells + chest).
9. Loot: shells in End City chest.
10. Build, fix errors, EBOOT.PBP, regenerate diffs, README, PPSSPP check.

## Goal
Extend OldGenCraft (Minecraft Java 1.5.2 PSP homebrew port) with:
Elytra item + gliding physics + End Ship structure + Sky Phantom mob.
Output: rebuilt EBOOT.PBP + `elytra_patch.diff` + README docs + PPSSPP validation.

## Repo / environment
- Repo: `C:\Users\USER\OneDrive\Desktop\Devin Work\OldGenCraft` (git clone of
  `Pencea-Flavius/OldGenCraft`, HEAD `312b63e`).
- PSPSDK toolchain: `/c/pspdev` (binaries in `/c/pspdev/bin`).
  `psp-g++` is a NATIVE WINDOWS binary — MUST use `C:/pspdev/psp/sdk` style
  paths (NOT `/pspdev/...` MSYS paths) or `__has_include(<pspkernel.h>)` fails
  and `sysTimeUs`/`sysTimeUs64` link as undefined.
- Build command (run from repo root):
  `PATH="/c/pspdev/bin:$PATH" /c/msys64/usr/bin/make.exe PSPSDK=C:/pspdev/psp/sdk`
- Output: `EBOOT.PBP` at repo root (plus `mcpsp-menu.elf` etc.).
- PPSSPP Gold 1.12.3: `C:\Users\USER\Downloads\PPSSPP Gold 1.12.3 (Windows)\PPSSPP\PPSSPPWindows64.exe`
  (launch with the EBOOT.PBP path as argument to test).
- Baseline (unmodified) build was verified to produce EBOOT.PBP earlier.

## Completed work
All source changes are in and compiling (one typo fixed: `std::nother` ->
`std::nothrow` in gen_end_decorate.cpp:206).

### Elytra item (ID 452, `ITEM_ELYTRA`)
- `src/world/item/item.h`: `ITEM_ELYTRA = 452` enum entry.
- `src/world/item/item.cpp` `Item::initItems()`: registered as `ArmorItem`
  chestplate, `ArmorMaterial` durabilityMultiplier 27 (=> 432 durability),
  healthPerSlot chest=13 (matches vanilla elytra 13? verify), name "Elytra".
  NOTE: verify exact registration line if unsure — check `git diff`.
- `src/gpu/item_icons.h`: `kItemIcon` index 196 (item 452-256) -> atlas cell 337.
- `data/images/gui/gui_blocks.png`: placeholder Elytra icon drawn at cell 337
  (pixel origin 272,416) via PIL. Cell 337+ were verified free.
- `src/world/item/creative_items.cpp`: added to tools/armor creative tab.
- `src/client/gui/hud.cpp`: small change (see `git diff src/client/gui/hud.cpp`).
- `src/world/item/item.cpp` may also have use_description_ids/name entry.

### Gliding physics (`src/world/entity/player.{h,cpp}`)
- `Player::isGliding()`: checks falling + `armor[SLOT_TORSO]` is ITEM_ELYTRA.
- `Player::applyGlide()`: replaces gravity in `travelInner`/`Mob::travel` air
  branch; forward accel from camera dir (`xRot`/`yRot`, forward vector
  `(-cp*sy, sp, cp*cy)` per local_player.cpp convention); horizontal + vertical
  speed caps; normal `move()` collision still used.
- Elytra durability: `glideDamageTimer >= 100` ticks (5s) -> `armor[SLOT_TORSO].hurt(1)`.
- Added `#include "world/item/armor_item.h"` near top of player.cpp (was missing).

### End Ship (`src/world/level/levelgen/gen_end_decorate.cpp`)
- `END_SHIP_ODDS = 160` (~1 per 160 chunks), `END_SHIP_MIN_DIST_SQ` keeps it away
  from spawn island; `endShipPlace()` builds plank/slab/end-stone boat hull,
  places `BLOCK_CHEST`, creates `ChestTileEntity` via placement-new
  `new (std::nothrow)`, `g_level.setTileEntity(...)`, fills
  `chest->container.setItem(0, &elytra)` with `ItemInstance(ITEM_ELYTRA,1,0)`,
  sets `isBonusChest = true`. Hooked into `endPostProcessPhase()`.

### Sky Phantom mob (entity ID 44, `IdSkyPhantom`)
- `src/world/entity/entity_types.h`: `IdSkyPhantom = 44`.
- `src/world/entity/mob_category.h`: `MobCategory::baseTypeOf` entry.
- `src/world/entity/mob_factory.cpp` + `entity_factory.cpp`: creation + FITS asserts.
- `src/world/entity/entity_renderer_id.h`: `ER_SKYPHANTOM_RENDERER` before ER_COUNT.
- `src/client/renderer/entity/entity_render_dispatcher.cpp`: renderer assignment.
- `src/world/entity/monster/sky_phantom.{h,cpp}`: FlyingMob-style circling/swoop AI,
  despawns on Peaceful.
- `src/client/renderer/entity/sky_phantom_renderer.{h,cpp}`: MobPart/mobBuildBox
  low-poly model; `data/images/mob/phantom.png` 64x32 texture.
- `src/world/level/mob_spawner.cpp`: overworld monster spawn weight 1 (rare).
- `src/gpu/spawn_egg_colors.h` + `creative_items.cpp`: spawn egg in Misc tab.
- `sources.mk`: added sky_phantom.cpp + sky_phantom_renderer.cpp.

## Build status / issues hit
- Build #1 failed: missing `ArmorItem` decl in player.cpp -> added include.
- Build #2 failed: `'nother' is not a member of 'std'` typo -> fixed to `std::nothrow`.
- Build #3 failed at LINK: undefined `sysTimeUs`/`sysTimeUs64`. Root cause: ~800
  STALE `.o` files dated Dec 29 from an old host-toolchain build that took the
  `#else` branch of `src/platform/sys.h` (no pspkernel.h). Fix: deleted ALL `.o`/`.d`
  and started a CLEAN rebuild (in progress, shell `a11175`, started ~15:35).
- Command used for rebuild:
  `PATH="/c/pspdev/bin:$PATH" /c/msys64/usr/bin/make.exe PSPSDK=C:/pspdev/psp/sdk`
  (full output log: `C:\Users\USER\AppData\Local\Temp\devin.exe-overflows\shell-a11175-1e2366be55e94dd4\content.txt`)

## Patch file
- `elytra_patch.diff` at repo root — generated via `git diff` after
  `git add -N` on the 5 new files (phantom.png, sky_phantom.{h,cpp},
  sky_phantom_renderer.{h,cpp}). 24 files, +390/-4. Regenerate after any further
  source edits: `git add -N <new files> && git diff > elytra_patch.diff`.

## README
- Added "Elytra, gliding and the End Ship" section to `README.md` before `## Credits`.
  Claims verified against code: item 452, glide damage 1 per 100 ticks,
  END_SHIP_ODDS=160, entity.44, spawn weight 1.

## Remaining steps
1. DONE: clean rebuild succeeded — `EBOOT.PBP` (5,472,084 bytes) at repo root,
   zero compile errors/warnings. All ~800 stale .o files were rebuilt.
2. DONE: `elytra_patch.diff` generated (24 files, +390/-4).
3. PPSSPP: launched `PPSSPPWindows64.exe EBOOT.PBP` — process alive, memory grew
   to ~355 MB (game running, no crash). Interactive verification of Elytra /
   gliding / End Ship still needs a human at the controls — ask user to check
   the open PPSSPP window.
4. Regenerate `elytra_patch.diff` if any further source edits:
   `git add -N data/images/mob/phantom.png src/client/renderer/entity/sky_phantom_renderer.* src/world/entity/monster/sky_phantom.* && git diff > elytra_patch.diff`
   (then `git reset -q` to clear intent-to-add).
5. Final summary to user.

## Useful commands
- Check build errors: `grep -n "error" "<overflow log path>"`
- Git diff stat: `git diff --stat`
- Rebuild incremental: same make command (PATH must include /c/pspdev/bin).

## Update: official-look pass (phantom + elytra)
- Sky Phantom model (`sky_phantom_renderer.cpp`): bigger head, longer swept-back
  horns, wingspan +-46 (was +-34), flatter wider body, TWO tail segments
  (P_TAIL + P_TAIL2) with sine sway; shadow radius 0.9.
- `data/images/mob/phantom.png` regenerated 64x32 via
  `tools/make_phantom_assets.py` (PIL): wing membrane w/ rib stripes, eyes on
  head, dark beak, pale horns, shaded body/tail.
- `sky_phantom.cpp` AI: orbits higher (+8) & wider (radius 12-22), swoops from
  above, NOW DEALS DAMAGE — swoop contact <1.6 blocks hurts target for 3 with
  25-tick cooldown (phantom is FlyingMob->Mob, has no Monster::doHurtTarget).
  canSpawn now requires night (`!level->isDay()`).
- Elytra: `ELYTRA_MATERIAL` durability mult 27 -> 64 => maxDamage 16*64=1024
  (was 432), ~85 min of glide at 1 dmg/100 ticks.
- Elytra icon redrawn in `gui_blocks.png` cell 337 (px 272,416): wing silhouette
  w/ feather notches + purple accent.
- Rebuilt OK, `elytra_patch.diff` regenerated (includes all changes).
- PPSSPP relaunched with new EBOOT.PBP.
- PENDING big task: full 1.9 feature set (Purpur, Shulker, Mini End City,
  firework boost, shields, lingering potions, dragon's breath, end rods, chorus)
  — exploration done, NO code written yet. See todo list / earlier notes.

## TASK D: Combat & Equipment Expansion (1.9-1.16 inspired) — IN PROGRESS
Goal: shields+offhand, attack cooldown, full netherite set, ancient debris/netherite block, 7 enchantments, 2 effects, loot/creative/strings/icons, build+diff+PPSSPP+README.

### Key API facts discovered
- Item ids free from 462. Block ids free: 251,252. Enchant ids free: 8-15,22-31,36-47,52-55. MobEffect ids free: 22,23 (NUM_EFFECTS=32, kEffects[32], kMobEffectIcon[32][2] in gui_atlas.h).
- ArmorMaterial(durMult,p0..p3,enchantVal); statics CLOTH(5,1,3,2,1,15) CHAIN(15,2,5,4,1,12) IRON(15,2,6,5,2,9) GOLD(7,2,5,3,1,25) DIAMOND(33,3,8,6,3,10). getTierItemId maps material->repair item.
- Damage path: Mob::hurt->actuallyHurt->getDamageAfterArmorAbsorb (armor+enchant prot) ->getDamageAfterMagicAbsorb (RESISTANCE effect+ench prot). DamageSource: isFire(), isProjectile(), type enum (wither, dragonbreath, lava?).
- Player::attack(Entity*) ~player.cpp:483 — melee dmg, ench bonuses, knockback, fire aspect. Attack cooldown hook here.
- Block break: gamemode.cpp ~line 294 calls Tile::playerDestroy(w,player,x,y,z,data) per block; mineBlock(sel,...) called just before on selected item. Vein miner hook: after playerDestroy, scan connected same-id blocks (cap ~16) and call playerDestroy+setAir on each.
- Item::use(item,player,world), getMaxUseDuration, releaseUsing, isUsingItem/useItemDuration on Player (bow-style hold). Shield blocking = hold-use while offhand shield equipped.
- EnchantmentHelper: getEnchantmentLevel(id, ItemInstance*), getEquipmentLevel(id, Entity*) [armor slots], getEnchantments(item)->EnchantmentMap. Enchantment subclasses override virtuals; categories: all, armor, armor_feet/legs/torso/head, weapon, digger, bow.
- Enchantment::staticCtor registers via new XEnchantment(id,FREQ_*,category); auto-appears in enchanting UI via getAvailableEnchantmentResults. EnchantedBookItem::createForRandomLoot picks random loot enchants.
- Player armor: ItemInstance armor[NUM_ARMOR=4]; getArmor(slot)/setArmor. ArmorItem::use equips. Offhand: add ItemInstance offhand to Player + ShieldItem::use toggles equip.
- Nether gen: gen_hell_decorate.cpp H_QUARTZ phase ~line 236: oreFeature(w,r,x,y,z,BLOCK_ORE_QUARTZ,13,BLOCK_NETHERRACK) x16. Add rare debris blobs here (y<40).
- Loot: structure_piece WeighedTreasure arrays in *pieces.cpp (village/stronghold/nether_bridge); end city chest I control in gen_end_decorate.
- OreTile pattern for debris: custom Tile dropping ITEM_NETHERITE_SCRAP; needs mine-tier check — check Tile::getDestroySpeed/mineable mechanism (diamond pick requirement) during impl.
- Tools: Item::Tier nested class WOOD(0,59,2,0,15) STONE(1,131,4,1,5) IRON(2,250,6,2,14) EMERALD(3,1561,8,3,10) GOLD(0,32,12,0,22) — add NETHERITE tier; tools WeaponItem/PickaxeItem/HatchetItem/ShovelItem/HoeItem take Tier.
- Armor render: check player renderer armor layer handling during impl (may reuse diamond layer or tint).
- icons: ic(col,row) cells in gui_blocks.png (16x16 cells, painted via tools/make_shulker_assets.py pattern); darken-copy diamond icons for netherite tools.
- Effects: MobEffect ids — add WITHER_RESISTANCE=22 (reduces wither dmg in actuallyHurt), MOMENTUM=23 (speed after hit; hook getSpeed like MOVEMENT_SPEED). Register kEffects + kMobEffectIcon + hud.

### Planned IDs
- items: NETHERITE_SCRAP=462, NETHERITE_INGOT=463, SHIELD=464, tools 465-469, armor 470-473
- blocks: ANCIENT_DEBRIS=251, NETHERITE_BLOCK=252
- enchants: SWIFT_STRIKE=22, REINFORCED_SHIELD=23, SOUL_SPEED=24, NETHER_FORTITUDE=25, VEIN_MINER=26, HEAVY_BLADE=27, ENDURANCE=28
- effects: WITHER_RESISTANCE=22, MOMENTUM=23

## TASK D STATUS: CODE COMPLETE, BUILT
- All systems implemented: shield+offhand (gamemode use-routing, actuallyHurt 70%/projectile-block/durability/frontal, travelInner 50% slow), attack cooldown (attackCooldownTicks, swift/heavy adjust), netherite set (Tier::NETHERITE 2031/9/4/15, ArmorMaterial NETHERITE 37/3,8,6,3/15), Ancient Debris (block 251, drops 1-2 scrap, nether gen y8-32 rare) + Netherite Block (252, blast resist 1200), 7 enchantments (ids 22-27 wait: 22,23,24,25,26,27,28 registered in enchantment.cpp staticCtor), effects WITHER_RESISTANCE=22 + MOMENTUM=23, recipes (ingot=4scrap+4gold, 9ingot=block, 11 diamond upgrades, shield=planks+iron), loot (stronghold chest +5 entries TREASURE_ITEMS_COUNT=19, end city chest scrap+sword), creative tab, strings (23 new IDS), icons (gui_blocks cells 400-411 via kItemIcon slots 153-164, terrain cells 140/222/223/239), armor render fix (player_model.cpp mat remap for NETHERITE material).
- Build: EBOOT.PBP clean. Diff: netherite_patch.diff.
- PPSSPP: TBD launch.
- Task C remnants STILL PENDING: fireworks boost, End Rods, lingering potions/Potion Cloud, dragon's breath, chorus plants/fruit.
