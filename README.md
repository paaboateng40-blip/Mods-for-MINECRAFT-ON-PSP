<div align="center">

<img src=".github/assets/splash.gif" width="768" alt="Minecraft: Old-Gen Edition">

**The Minecraft you grew up with, on the console you grew up with.**

[![Release](https://img.shields.io/github/v/release/Pencea-Flavius/OldGenCraft?label=release&color=5b8731)](https://github.com/Pencea-Flavius/OldGenCraft/releases/latest)
[![Downloads](https://img.shields.io/github/downloads/Pencea-Flavius/OldGenCraft/total?color=5b8731)](https://github.com/Pencea-Flavius/OldGenCraft/releases)
[![Build](https://img.shields.io/github/actions/workflow/status/Pencea-Flavius/OldGenCraft/build.yml?branch=main)](https://github.com/Pencea-Flavius/OldGenCraft/actions/workflows/build.yml)
[![License](https://img.shields.io/badge/engine-GPL--3.0-blue)](LICENSE)
[![Discord](https://img.shields.io/badge/Discord-join-5865F2?logo=discord&logoColor=white)](https://discord.gg/uQddmU7Vra)

[**Download**](https://github.com/Pencea-Flavius/OldGenCraft/releases/latest) ·
[Install](#install) ·
[Minecraft's files](#minecrafts-files) ·
[Controls](#controls) ·
[Widescreen and gamma](#widescreen-gamma-and-brightness) ·
[Skins and textures](#skins-and-texture-packs) ·
[Build](#building-from-source) ·
[Credits](#credits)

</div>

The PSP never got Minecraft. Neither did the PlayStation 2 or the GameCube, and the Wii had to
watch the Wii U get it instead. This is what it could have looked like: the menus, the crafting
screen and the tutorial island of the old console editions, with the gameplay of **Java Edition
1.5.2** underneath, squeezed until it fit in the 32 MB of the very first PSP.

And since a lot of us have an old phone in a drawer as well, it now runs on **Android**, from
2.0 up to whatever came out this year.

<table align="center">
<tr>
<td align="center" width="33%"><img src=".github/assets/wither.png" alt="The Wither with its shield"><br>The Wither</td>
<td align="center" width="33%"><img src=".github/assets/fireworks.png" alt="Fireworks and a beacon at night"><br>Fireworks and beacons</td>
<td align="center" width="33%"><img src=".github/assets/redstone.png" alt="Hoppers, comparators and redstone lamps"><br>Hoppers and comparators</td>
</tr>
<tr>
<td align="center" width="33%"><img src=".github/assets/armor.png" alt="Mobs wearing armor"><br>Mobs in armor</td>
<td align="center" width="33%"><img src=".github/assets/witch.png" alt="A witch drinking a potion"><br>Witches</td>
<td align="center" width="33%"><img src=".github/assets/minecarts.png" alt="Minecarts with TNT, hoppers and chests"><br>TNT and hopper minecarts</td>
</tr>
</table>

<div align="center"><sub>All of these were taken in the PSP version. The 3DS has <a href="#on-the-nintendo-3ds">its own</a>.</sub></div>

## Platforms

| Platform | Status | Runs on |
|---|---|---|
| **PSP** | ✅ Stable | Every model, including the 32 MB PSP-1000, and PPSSPP |
| **PlayStation 2** | ✅ Playable | USB, MX4SIO, MMCE or hard drive, and PCSX2 |
| **Android** | ✅ Playable | Android 2.0 and newer, ARM and x86, by touch or with a gamepad |
| **PC (Linux)** | ✅ Playable | Any machine with OpenGL 2.1 |
| **Wii** | ✅ Playable | Played on real consoles |
| **GameCube** | 🚧 Work in progress | Runs on a real GameCube, but not tested much yet |
| **Xbox** (the first one) | 🚧 Work in progress | Runs in the xemu emulator, not tried on a real console yet |
| **Nintendo 3DS** | ✅ Playable | Made for the first 3DS and 2DS, not just the New ones. Played on real consoles |

> [!WARNING]
> **The GameCube and Xbox builds are still a work in progress.** Few people have played the GameCube one,
> and nobody has tried the Xbox one on a real console yet. Expect bugs, and if you try them, please
> [tell us how it went](#reporting-a-bug).

## What you can do in it

Dig in on the first night. Find a village and get cheated by a librarian. Tame a wolf, lose it in
a ravine, get another one. Go down to the Nether for blaze rods, come back without your armor,
find the stronghold and take on the Ender Dragon. Then build the Wither, in a place you do not
care about.

- **Worlds** of 864×864 blocks with biomes, caves, ravines, villages, strongholds, mineshafts
  and temples. Superflat, the **Nether** and the **End** are there too.
- **Survival and Creative**, with hunger, experience, enchanting, brewing, anvils, trading,
  four difficulties and game rules.
- **Redstone** up to 1.5: comparators, hoppers, droppers, daylight sensors, weighted plates and
  every minecart.
- **Beacons, fireworks, written books, maps, weather** and a jukebox with all its discs.
- The **console interface**: crafting by category, the tutorial world, 60 achievements, skin
  packs and texture packs.

There is no multiplayer. You will have to show your house to people the old way, by handing
them the console.

## On Android

One APK for every phone, whether it is from 2010 or from last week.

- **The old Pocket Edition arrows**, the way they were before the joystick. If you would rather
  aim with a crosshair, turn on Split Controls.
- **Move any button** where your thumb wants it, make it bigger or fade it out.
- **Made for fingers:** drag items between slots, flick through lists, tap a line on a sign or a
  page in a book and write there.
- **Plug in a gamepad** and the touch buttons disappear. Touch the screen and they come back. The
  buttons and touchpads of the **Xperia Play** are supported, but nobody has tried them on a real
  one yet.
- **Your worlds are yours.** They sit in `games/com.mcoldgen` on the phone's storage, next to your
  skin and texture packs, and stay there if you uninstall the game.
- No ads, no account, and it never asks for the internet.

## On the Nintendo 3DS

Built for the first 3DS and the 2DS, and laid out for two screens the way Minecraft's own New 3DS
edition was.

<div align="center"><img src=".github/assets/3ds.png" alt="Playing, crafting and writing a sign on the 3DS's two screens"></div>

- **Nothing in the way of the world.** It has the whole top screen. The hotbar, your coordinates, a
  map that fills in as you walk and the buttons for the inventory, crafting and pause are below.
- **Look around with the stylus** by drawing it over the map, or with a New 3DS's C-stick.
- **The Circle Pad Pro does not work.** I do not own one and could not get it working, so the option is
  gone. If you have one and can make it work on a real 3DS, please open a pull request.
- **Big slots.** Chests, furnaces, crafting, trading and the Creative inventory fill the bottom
  screen, and the recipe or the item you picked is shown on the top one.
- **Signs and books** stay on the top screen while you write them with the console's own keyboard.
- **The console menus are still here**, and all of them work with the stylus: tap, or draw a list
  up and down.
- **View Distance goes up to Very Far**, 8×8 chunks. Nobody knows yet how fast that is on a real one.

## Install

Take the file for your platform from the
[**latest release**](https://github.com/Pencea-Flavius/OldGenCraft/releases/latest).
Every zip has a `README.txt` with the same steps.

| Platform | What to do |
|---|---|
| **PSP** | Copy the `PSP` folder onto the memory stick, then start the game from the Game menu. Needs a custom firmware. |
| **PPSSPP** | Open `EBOOT.PBP`. |
| **PlayStation 2** | Copy `MCOLDGEN` onto the drive, then start `mcps2.elf` from a launcher such as wLaunchELF. |
| **PCSX2** | Turn on *Enable Host Filesystem*, then start `mcps2.elf`. |
| **Android** | Open the `.apk` on the phone and allow the installation. Say yes when it asks for storage, that is where your worlds go. |
| **PC (Linux)** | Install SDL2, libmpg123 and libpng, [get Minecraft's files](#minecrafts-files), then run `play.sh`. |
| **Wii** | Copy the `apps` folder onto the SD card, then start the game from the Homebrew Channel. |
| **Nintendo 3DS** | Install the `.cia` with FBI and start the game from the HOME menu. Or copy the `3ds` folder from the zip onto the SD card and use the Homebrew Launcher. For sound, dump the DSP firmware once from Luma3DS's Rosalina menu. |
| **GameCube** 🚧 | Start the `.iso` from Dolphin, Swiss or a drive replacement. |
| **Xbox** 🚧 | Copy the `MCOLDGEN` folder to the hard drive of a modded console, for example into `E:\Games`, and start it from your dashboard. |

> [!IMPORTANT]
> **Worlds from v1.x and from Pocket Edition do not open in v2.** The world format is new. The
> PSP version installs in its own folder, `MCOLDGEN`, so your old game and its worlds stay where
> they are.

Keep the game and its `data` folder together. Worlds are saved in a `saves` folder next to the
game. On Android that folder is in `games/com.mcoldgen`, on the GameCube they go to an SD
card (FAT32, in a GC2SD, SD2SP2 or SD Gecko), or to a memory card with at least 64 free blocks
(a 59-block card is too small, and the storage of a FlippyDrive cannot be used), and on the Xbox to `E:\UDATA\4d434f47`. **Back them up before you update.**

## Minecraft's files

**You need your own copy of Minecraft: Java Edition.** Most of the textures, sounds and music belong to
Mojang, so they are not in this repository.

- **Consoles and Android:** the files on the [release page](https://github.com/Pencea-Flavius/OldGenCraft/releases/latest)
  are ready to play.
- **PC, the "Latest build" and anything you build yourself:** install Java Edition on your computer, then
  run `python3 get_minecraft_files.pyw` (it is next to the game, and in `tools/` here) and press the
  button. It needs `python3`, `tkinter` and `ffmpeg`. On Windows use `get_minecraft_files.exe` from the
  [Latest build](https://github.com/Pencea-Flavius/OldGenCraft/releases/tag/latest).

The program fills in the `data` folder, which goes next to the game: in `games/com.mcoldgen/` on Android
and in `3ds/mcoldgen/` for the 3DS's `.cia`. For the GameCube it makes the whole disc.

## Controls

Every layout is drawn in the game, under **Settings > Controls**.

| Platform | Controllers |
|---|---|
| **PSP** | Three layouts for the built-in buttons, one for a DualShock 3 and one for the PS Vita |
| **PlayStation 2** | DualShock 2, three layouts |
| **Android** | Touch, a gamepad, or the Xperia Play's own buttons |
| **PC** | Keyboard and mouse as in Java Edition, or a gamepad |
| **Wii** | Wii Remote + Nunchuk (point to look around, or Layouts 2 and 3: the stick looks and the D-pad walks; click in menus and type), Classic Controller, or GameCube pad |
| **Nintendo 3DS** | Buttons, with the stylus (or a C-stick) as the camera; four layouts |
| **GameCube** | GameCube pad (hold **Z** and press **Start** for Select) |
| **Xbox** | Xbox controller in any port, three layouts |

<details>
<summary><b>Using a DualShock 3 or Sixaxis on the PSP Go</b></summary>

<br>

Pair the controller with the console and install
[**VanillaDS3Remapper**](https://github.com/rereprep/VanillaDS3Remapper) by Total_Noob: put
`DS3Remapper.prx` in `seplugins/` and add this line to `ms0:/seplugins/game.txt`:

```
ms0:/seplugins/DS3Remapper.prx 1
```

Then pick **Layout 4**. Without the plugin the PSP never tells a game about L2, R2, L3, R3 or
the right stick. The layout stays greyed out until a controller shows up.

</details>

## Widescreen, gamma and brightness

All three are in **Settings > Graphics**.

| Platform | Gamma | Brightness | Widescreen |
|---|:---:|:---:|:---:|
| **Wii**, **Xbox** | ✅ | – | ✅ |
| **PC**, **Android** | ✅ | – | fits any screen |
| **PlayStation 2**, **GameCube** | – | ✅ | ✅ |
| **PSP**, **Nintendo 3DS** | – | ✅ | – |

- **Gamma** makes the whole picture lighter or darker, menus included. The finished picture has
  to go through the graphics chip once more. The Wii and the Xbox have the hardware for that, and
  so do PCs and phones. The other consoles have Brightness instead.
- **Brightness** lights up only the dark places in the world, like caves and the night.
- **Widescreen** gives you a wider view of the world on a 16:9 TV. The menus, the hotbar and the
  icons do not change, and **that is on purpose**: they are pixel perfect, and squeezing them to
  fit would make the icons and the text uneven.

## Skins and texture packs

No packs come with the game. The eight default console skins are built in, and you can add
your own packs. They go in two folders, `skinpacks` and `texturepacks`. If they are not there,
make them:

| Platform | Skin packs | Texture packs |
|---|---|---|
| **PSP** | `PSP/GAME/MCOLDGEN/data/skinpacks/` | `PSP/GAME/MCOLDGEN/data/texturepacks/` |
| **PlayStation 2** | `MCOLDGEN/data/skinpacks/` | `MCOLDGEN/data/texturepacks/` |
| **Wii** | `apps/mcwii/data/skinpacks/` | `apps/mcwii/data/texturepacks/` |
| **Nintendo 3DS**, `.cia` and `.3dsx` | `3ds/mcoldgen/data/skinpacks/` | `3ds/mcoldgen/data/texturepacks/` |
| **Xbox** | `MCOLDGEN/data/skinpacks/` | `MCOLDGEN/data/texturepacks/` |
| **Android** | `games/com.mcoldgen/skinpacks/` | `games/com.mcoldgen/texturepacks/` |
| **PC** | `data/skinpacks/`, next to the game | `data/texturepacks/`, next to the game |
| **GameCube** | on the disc, see below | on the disc, see below |

The folders are on the memory stick, SD card, USB stick or phone storage the game is on. With the
`.cia`, the game itself is installed, but its packs still go in that folder on the SD card.

The GameCube reads packs only from its disc, and the `.iso` you download has none. To add some, put
them in `data/skinpacks/` and `data/texturepacks/` here, [build the game](#building-from-source)
and run `python3 tools/mkdisc_gc.py`, which makes the disc.

<details>
<summary><b>Skin packs</b></summary>

<br>

The game reads the `.pck` skin packs of the console editions. Put them in the `skinpacks` folder,
one file per pack, and pick a skin under **Change Skin**.

**Supported:** little- and big-endian packs, 64x32 and 64x64 skins, classic and slim
(Alex) arms, capes, extra boxes and the animation flags.

**Not supported:** HD skins, Java and Bedrock packs, and the additions made by fan forks.

[PCK Studio](https://pckstudio.xyz/) can open, edit and make packs. For a single skin without a
pack, replace `data/images/skins/skin.png` with your own 64x32 or 64x64 PNG.

</details>

<details>
<summary><b>Texture packs</b></summary>

<br>

A texture pack is a folder in `texturepacks` with a `pack.txt` and the pictures it
changes. Everything else comes from the game.

```
texturepacks/My Pack/
├── pack.txt          name=My Pack
│                     desc=My first texture pack
├── icon.png          32x32, optional
└── images/           same names and folders as data/images/
```

Keep the size of every picture and save it as a PNG without interlacing.

**Items:** the game draws items, in your hand too, and the block icons from
`images/gui/gui_blocks.png`, not from `gui/items.png`. Start from the game's own `gui_blocks.png`
and paint your 16x16 items over the ones in it.

You choose the pack when you create a world, or later in its World Settings.

</details>

## Building from source

The `data` folder here is not complete: [get Minecraft's files](#minecrafts-files) first, or the game
you build will ask for them.

| Platform | Toolchain | Command | Result |
|---|---|---|---|
| PSP | [PSPDEV](https://github.com/pspdev/pspdev) | `make` | `EBOOT.PBP` |
| PlayStation 2 | [PS2DEV](https://github.com/ps2dev/ps2dev) | `make -f Makefile.ps2` | `build/ps2/mcps2.elf` |
| Android | [SDK](https://developer.android.com/studio) 35, NDK r10e, r16b and r27c, JDK 17 | `make -f Makefile.android` | `build/android/mcoldgen.apk` |
| PC (Linux) | g++, SDL2, libmpg123, libpng | `make -f Makefile.pc` | `build/pc/mcpsp` |
| Wii | [devkitPPC](https://devkitpro.org/) | `make -f Makefile.wii` | `build/wii/mcwii.dol` |
| GameCube 🚧 | [devkitPPC](https://devkitpro.org/) | `make -f Makefile.gc` | `build/gc/mcgc.dol` |
| Xbox 🚧 | [nxdk](https://github.com/XboxDev/nxdk) with its libraries built | `make -f Makefile.xbox xbe` | `build/xbox/disc/default.xbe` |
| Nintendo 3DS | [devkitARM](https://devkitpro.org/), 3ds-libpng | `make -f Makefile.3ds` | `build/3ds/mcoldgen.3dsx` |

`packaging/package.sh VERSION psp` then makes the same file as on the releases page, in `dist/`.

Android really does need three NDKs: the oldest phones, the 32-bit ones and the 64-bit ones each
stopped being supported at a different time. The Makefile looks for them in `~/Android/Sdk/ndk`.
The first build also makes a signing key, `~/Android/mcoldgen.keystore`. Keep it, or your next
build will not install over this one.

<details>
<summary><b>How a whole world fits in 32 MB</b></summary>

<br>

- **Blocks** are stored in 16×16×16 sections, as in the console editions. A section of one
  block, such as air or stone, costs nothing. Others use 4 bits per block and a palette of 16,
  or a full byte when they need more.
- **Block data** takes 4 bits per block, and only in the columns that have any.
- **Light** is kept in 16×16 planes. Planes with a single value, which are most of them, take
  one index entry.

Only the chunks around you are in memory. The rest are on the memory stick, compressed, and
are read as you walk. A PSP-1000 keeps an 8×8 chunk window and offers the Tiny and Short view
distances. Every other PSP keeps 16×16 and goes up to Far.

The game itself is the same code everywhere. Each platform has its own small backend under
`src/platform/` and `src/render/`.

</details>

## Reporting a bug

[Open an issue](https://github.com/Pencea-Flavius/OldGenCraft/issues/new/choose) and say
what happened and on which console or phone. For questions and help there is the
[Discord](https://discord.gg/uQddmU7Vra).

## Elytra, gliding and the End Ship

This build adds a small gameplay patch on top of Java Edition 1.5.2:

- **Elytra** (`item.452`): a chestplate-slot item with 432 durability and no armor
  points. It appears in the *Tools, Weapons & Armor* creative tab.
- **Gliding**: equip the Elytra, jump from a height, and hold forward to glide.
  Gravity is reduced while airborne, forward speed builds with how steeply you dive,
  and horizontal/vertical speeds are capped for PSP performance. Collision detection
  is unchanged, so you still land and take fall damage normally. The Elytra loses 1
  durability every 5 seconds of gliding (Unbreaking works).
- **End Ship**: a small boat-shaped structure of planks, slabs and end stone now
  generates rarely in the End, hovering above the terrain. Its chest contains one
  Elytra. Ships spawn about once per 160 chunks (roughly one per 2.5 km²) at random
  heights above the ground, never near the central island.
- **Sky Phantom**: a large low-poly flying mob (`entity.44`). It circles players
  within ~64 blocks and occasionally swoops at them. It spawns rarely as a natural
  monster, despawns on Peaceful difficulty, and has a spawn egg in *Miscellaneous*.

### Finding the Elytra

Reach the End (`/end` or the stronghold portal). Fly outward from the main island
and look for a small wooden ship floating above the void — each one has a chest
with an Elytra inside. Because generation is deterministic per world seed, ships
always appear in the same places for a given world.

### Limitations

- The Elytra icon is a simple placeholder sprite; the Sky Phantom uses a
  low-poly box model with a small 64x32 texture.
- Gliding is a simplified model: no pitch-based lift vector, no elytra durability
  loss on hard landings, and speed caps are tuned for the PSP CPU.
- The End Ship is a single-room structure without the vanilla ship's masts,
  shields or treasure chests.

## Minecraft 1.9-inspired content: Purpur, Shulkers and Levitation

A second patch adds a set of Java Edition 1.9 features as custom engine
extensions:

### Blocks and items

- **Purpur Block / Pillar / Slab / Stairs** (blocks 245–249): stone-type blocks
  with pale-purple textures. Slabs stack into double slabs like normal slabs,
  stairs rotate to face the player. Crafting: 2 Purpur Block → 1 Pillar,
  4 Pillar → 1 Block, 3 Block → 6 Slab, 6 Block → 4 Stairs.
- **Shulker Shell** (`item.460`): dropped by Shulkers, found in Mini End City
  chests.
- **Shulker Box** (block 250): a portable chest. Craft it from a Chest plus 2
  Shulker Shells. Right-click to open its 27-slot inventory; breaking it spills
  the contents like a regular chest.

### Shulker

A new mob (`entity.91`) with 30 health and very high armor. It clings to the
side of a block, opens its lid when a player comes close, and spits slow
homing **Shulker Bullets** (`entity.92`) that apply **Levitation** on hit.
Kills drop 1–2 Shulker Shells. A spawn egg is in *Miscellaneous*.

### Levitation

New status effect (id 21): while active, gravity is replaced by a gentle upward
drift scaled by the effect level, and fall damage is completely suppressed.
The effect icon appears in the HUD like other potion effects.

### Mini End City

A small purpur tower now generates rarely in the End (about once per 110
chunks, never near the central island or the End Ship spawn area). It has a
front door, a slab roof, one loot chest (2 Shulker Shells + 1 Diamond) and one
Shulker guarding the interior.

### Limitations

- The Shulker Box stores items in a normal chest inventory; contents spill on
  break rather than staying inside the dropped item (no NBT item data on PSP).
- The Shulker model is a low-poly two-part cube; bullet homing is gentle and
  capped for performance.
- Mini End Cities are smaller than vanilla's and spawn less often.

## Combat & equipment expansion: Shields, Netherite and new enchantments

### Shields and the off-hand slot

The **Shield** (crafted from 6 planks + 1 iron ingot) equips into a new
off-hand slot: select it and press the use button — it moves to the off-hand
and press-and-hold use again to raise it. While blocking:

- Frontal hits take only **30% damage** (70% reduction); hits from behind or
  the side take 50%.
- **Projectiles are fully negated** when blocked head-on.
- Movement is slowed to 50% and a blocking pose plays on the character.
- Each blocked hit costs 1 durability (336 max); the shield breaks at 0.
- Releasing use lowers the shield.

### Attack cooldown

Melee swings now have a cooldown (~0.5 s) instead of allowing unlimited
spam-click damage: attacks landed during the cooldown deal only 25% damage.
Enchantment levels adjust the timer (see below).

### Netherite progression

- **Ancient Debris** — rare ore in the Nether (y 8–32), very slow to mine,
  drops 1–2 **Netherite Scrap**.
- **Netherite Ingot** — 4 scrap + 4 gold ingots. 9 ingots make a
  **Netherite Block** (very blast resistant, decorative/storage).
- **Netherite gear** — upgrade any diamond tool, weapon or armor piece with
  one ingot (shapeless). Stats beat diamond: tools use 2031 durability with
  faster digging, the sword hits harder, and the armor has the highest
  defense plus knockback resistance.
- Loot: stronghold chests and Mini End City chests can contain scrap,
  ingots and netherite gear (the End City sword is always Sharpness I).

### New enchantments

All seven appear in the enchanting table and on enchanted-book loot:

| Enchantment | Applies to | Effect |
|---|---|---|
| Swift Strike | swords, axes | faster attack cooldown, grants Momentum on hit |
| Reinforced Shield | shields | 40–80% chance per level to ignore block durability loss |
| Soul Speed | boots | speed boost while standing on soul sand |
| Nether Fortitude | armor | -33% fire/lava damage, -10% knockback |
| Vein Miner | pickaxes | breaking an ore also breaks up to 16 connected ore blocks |
| Heavy Blade | swords, axes | +damage, slower attack cooldown |
| Endurance | armor | 20–60% chance per piece per hit to ignore durability loss |

### New status effects

- **Wither Resistance** (effect 22): Wither damage reduced by a third.
- **Momentum** (effect 23): +20% move speed per level for 3 s after a
  Swift Strike melee hit.

### Limitations

- The off-hand is a single dedicated slot, not a full second inventory;
  there is no dedicated off-hand render layer, so the shield is not drawn
  in the left hand (the block pose still plays).
- Ancient Debris has no harvest-level gate (the 1.5.2 engine has none); it
  is simply very slow to break by hand.
- Vein Miner is capped at 16 blocks per swing for PSP performance.
- Netherite armor reuses the diamond armor render layer with a dark tint.

## Credits

- [**Oreo**](https://github.com/Oreo80): help with the porting.
- [**CODINGBOTSTUDIO**](https://github.com/CODINGBOTSTUDIO): the code the 3D clouds are based
  on, and several leaks and shutdown bugs found, the redstone meshes kept after leaving a world
  among them.
- [**CYEVV**](https://github.com/CYEVV): the touch buttons on Android, the shape of the on-screen
  keyboard on PS2, Wii and GameCube, and the fix for in-game buttons that did not render with the
  4444 texture format.
- [**SzyZET777**](https://github.com/SzyZET777): two mesher optimisations and a cleaner queue
  for player edits, which also uncovered a bug.
- [**Stann**](https://github.com/ThatStann): the button icons, the controller drawings and the
  delete-world button.
- **Total_Noob**: [DS3Remapper](https://github.com/rereprep/VanillaDS3Remapper), which makes the
  extra DualShock buttons work on the PSP.
- [**MCPE-0.8.1**](https://github.com/oldminecraftcommunity/MCPE-0.8.1): the 0.8.1
  decompilation, used as a reference.
- [**DaedalusX64**](https://github.com/DaedalusX64/daedalus): `src/util/fast_memcpy.cpp` is its
  `memcpy_vfpu` (© 2009 Raphael, modified by Corn, GPL-2.0-or-later). Its renderer also taught
  this one how to build matrices and flush the cache.
- [**Alternate Current**](https://github.com/SpaceWalkerRS/alternate-current) by Space Walker:
  the redstone dust algorithm.
- [**minimp3**](https://github.com/lieff/minimp3) and [**libpng**](http://www.libpng.org): music
  and pictures on Android, and the music on the 3DS.
- Everyone on the [Discord](https://discord.gg/uQddmU7Vra) who tried a broken build and told us
  exactly how it broke.

## License

The engine code written for this port (world storage, renderers, meshers and platform
backends) is released under the **GNU General Public License v3.0**, see [LICENSE](LICENSE). If
you distribute a modified version, you have to publish its source under the same license. This
covers every version of the project. Copies received earlier under the MIT license keep those
terms.

Code taken from other projects is listed in [THIRD_PARTY_LICENSES.md](THIRD_PARTY_LICENSES.md).

**The GPL does not cover** the gameplay and world logic, which are based on Minecraft: Pocket
Edition and the Legacy Console Edition, or the game assets in `data/`. Those belong to Mojang AB
and Microsoft Corporation. The ones Java Edition has are not in this repository, see
[Minecraft's files](#minecrafts-files); the rest are included only to make this educational port run.

## Disclaimer

This is a non-commercial fan project. It is **not affiliated with or endorsed by** Mojang AB,
Microsoft, Sony or Nintendo, and all trademarks belong to their owners. If you hold rights to
something here and want it removed, open an issue.

It comes with **no warranty of any kind**. Running homebrew on your console is your own choice
and your own risk.
