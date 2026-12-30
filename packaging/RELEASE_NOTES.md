<div align="center"><img src="https://raw.githubusercontent.com/Pencea-Flavius/OldGenCraft/main/.github/assets/splash.gif" width="640" alt="Minecraft: Old-Gen Edition"></div>

Sheep are back, a new Host Options menu, Auto Swim, and a bigger crosshair. It also has every fix that was added to 2.1.2 after its first upload.

> [!NOTE]
> **All files were replaced on December 30, a few hours after the first upload,** with a fix for pistons. If you downloaded 2.1.3 before that, please download it again.

## Downloads

| Platform | File | Status |
|---|---|---|
| **PSP** | `Minecraft-Old-Gen-Edition-v2.1.3-PSP.zip` | Stable |
| **PlayStation 2** | `Minecraft-Old-Gen-Edition-v2.1.3-PS2.zip` | Playable |
| **Android** 2.0 and newer | `Minecraft-Old-Gen-Edition-v2.1.3-Android.apk` | Playable |
| **PC (Linux)** | `Minecraft-Old-Gen-Edition-v2.1.3-PC-Linux-x86_64.zip` | Playable |
| **Wii** | `Minecraft-Old-Gen-Edition-v2.1.3-Wii.zip` | Playable |
| **Nintendo 3DS** | `Minecraft-Old-Gen-Edition-v2.1.3-3DS.cia` (install with FBI), or the `.zip` for the Homebrew Launcher | Playable |
| **Xbox** (the first one) | `Minecraft-Old-Gen-Edition-v2.1.3-Xbox.zip` | Playable |
| **GameCube** | `Minecraft-Old-Gen-Edition-v2.1.3-GameCube-WIP.zip` | 🚧 Work in progress |

Each zip has a `README.txt` with the install steps.

> [!IMPORTANT]
> **You need to own Minecraft: Java Edition.** The PC version does not include its textures, sounds and music: the `README.txt` in the zip shows how to get them from your own copy.

> [!WARNING]
> **The GameCube build has not been tested much.** Expect bugs, and please report them.

**Updating from any 2.x version?** Your worlds still open. Back up your `saves` folder, then copy the new version over the old one. Worlds from v1.x and from Pocket Edition do not open.

## Changed since 2.1.2

**All platforms**
- Animals walk away and make room for others again, like on the consoles. Before, the area around you filled up with the same animals, so in some worlds sheep never appeared. Animals you keep in a pen stay.
- Host Options (in the Game Info menu) now has the full list from the later console versions, without leaving the world: fire, TNT, daylight cycle, keep inventory, mobs, loot, drops and regeneration, plus time of day, difficulty, game mode, weather and the world spawn point. Time, game mode, weather and spawn point need Host Privileges, which turns off achievements in that world.
- The game writes in the chat what you changed.
- A piston placed where there was already redstone power could push two ways at once and keep two arms. Now it pushes one way, and an extra arm in your world goes away when something next to it changes. This is the fix from the second upload.
- Auto Swim, a new option in Settings > Control: you swim up by yourself when you walk forward in water. It starts on for PSP and Android, and off for the rest.

**PlayStation 2, Wii, GameCube, Xbox and PC**
- The crosshair is twice as big at HUD Size 2 and 3.

**Xbox**
- No longer a work in progress: it runs well on real consoles.

**Wii**
- The triggers of a GameCube controller react when pressed a third of the way.

## Also new if you downloaded 2.1.2 early

These were added to 2.1.2 on December 29 and 30, after its first upload.

- **All platforms:** falling into water, still or flowing, no longer hurts.
- **GameCube:** the `.iso` starts from an SD card with Swiss, SD cards in a memory card slot are found, and Exit Game goes back to Swiss. Tested on a real GameCube. The card must be FAT32.
- **PlayStation 2:** 60 FPS is on by default, a missed read of the controller no longer stops the camera, and it should start from an SD card inside a memory card (MMCE) and from newer versions of wLaunchELF. **Not confirmed yet:** this was only tested in PCSX2, so we do not know if it fixes the camera delay or the freeze at the start on a real PS2. Please tell us in the issues if it is better, the same or worse.

Coming from an older version? The [2.1.2 notes](https://github.com/Pencea-Flavius/OldGenCraft/releases/tag/v2.1.2) and [2.1.1 notes](https://github.com/Pencea-Flavius/OldGenCraft/releases/tag/v2.1.1) list what else changed, and this version has it all.
