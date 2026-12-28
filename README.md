# Explosion List

Makes effects for explosions work again when you use [Open Limit Adjuster](https://github.com/GTAmodding/III.VC.SA.LimitAdjuster) with a higher limit for explosions. Without this add-on, some mods do not notice any explosion then, for example [Explosion Shockwave](https://libertycity.net/files/gta-san-andreas/250771-explosion-shockwave-deafness-effect-mod.html), [SA Proper Shaders](https://www.patreon.com/djjr) and [Alek's DualSense SA](https://github.com/Alexgg1014/aleks-dualsense-sa).

This is one part of [my custom GTA San Andreas mod set](https://github.com/Jorl17/gtasa-mods), the way in which I play the game.

## What you need

- GTA San Andreas **1.0 US** (`gta_sa.exe`). If you have the Steam or the Rockstar version, downgrade it to 1.0 US first.
- [Mod Loader](https://github.com/thelink2012/modloader) and an [ASI loader](https://github.com/ThirteenAG/Ultimate-ASI-Loader).
- [Open Limit Adjuster](https://github.com/GTAmodding/III.VC.SA.LimitAdjuster) 2.0.9 with a higher limit for explosions. Without it you do not need this add-on.
- [llvm-mingw](https://github.com/mstorsjo/llvm-mingw), to build the add-on. There is no finished file to download yet.

## Install

1. Install everything under "What you need".
2. Download this repository and build the add-on, see [Build and tests](#build-and-tests). You get the file `AppRecipes.ExplosionList.asi`.
3. Close the game. Make a new folder in `modloader`, for example `modloader/Explosion List`, and copy `AppRecipes.ExplosionList.asi` into it.
4. Start the game. Then open `AppRecipes.ExplosionList.log`, which is in the same folder. The line `1.0.0 on.` means that the add-on works. After you start a game, there is also a line with the new address of the list.

To remove the add-on, delete that folder.

I normally install my whole game with [App Recipes](https://github.com/Jorl17/app-recipes), my personal installer. You do not need it here.

## How it works

**The problem.** In the original game, the list of the 16 explosions is always at `0xC88950` (`CExplosion::aExplosions`). When `Explosions` is set in [Open Limit Adjuster](https://github.com/GTAmodding/III.VC.SA.LimitAdjuster), the list is in another place, and the memory at the old address stays empty. Mods that read the old address never find an explosion.

**The fix.** Once per frame, after the explosions are updated, we copy the first 16 entries to the old address. A new explosion always gets the first free place in the list. So an explosion is missing from the copy only when 16 others are active. The address of the list can change again when the list grows, so we read it from the game code in every frame.

### Addresses in gta_sa.exe 1.0 US

We read, call or change these addresses:

| Address | Name in the source | What it is |
|---|---|---|
| `0x736ACF` | `ADD_LIST` | add esi, <address of the array>, in CExplosion::AddExplosion |
| `0x73A365` | `UPDATE_CALL` | call CExplosion::Update, in CWeapon::UpdateWeapons |
| `0xC88950` | `ORIGINAL_LIST` | CExplosion::aExplosions, where other mods look for the explosions |

## Build and tests

Put the `bin` folder of [llvm-mingw](https://github.com/mstorsjo/llvm-mingw) in `PATH` and run this in a shell such as [Git Bash](https://git-scm.com/downloads):

    sh build.sh

There is no test for this add-on.

## Licence

GNU General Public License, version 3, see [LICENSE](LICENSE). GTA San Andreas belongs to Rockstar Games, and the other mods belong to their authors. This project has no connection to them.
