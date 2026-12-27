# Explosion List

Mods that look for explosions find them again when [Open Limit Adjuster](https://github.com/GTAmodding/III.VC.SA.LimitAdjuster) has moved the list.

An add-on for GTA San Andreas. It is part of [my custom GTA San Andreas mod set](https://github.com/Jorl17/gtasa-mods), the way in which I play the game. That repository lists all the parts.

## What you need

- GTA San Andreas **1.0 US** (`gta_sa.exe`). Other versions have other addresses, and Steam and Rockstar copies must be downgraded first.
- [Mod Loader](https://github.com/thelink2012/modloader) and an [ASI loader](https://github.com/ThirteenAG/Ultimate-ASI-Loader).
- [Open Limit Adjuster](https://github.com/GTAmodding/III.VC.SA.LimitAdjuster) 2.0.9 with a higher limit for explosions.

## Install

1. Install everything under "What you need".
2. Build the add-on, see "Build". There are no ready builds here yet.
3. Close the game and put the `.asi` file into a new folder in `modloader`, for example `modloader/Explosion List/`.
4. Start the game. The `.log` file next to the add-on says whether it works. To remove the add-on, delete the file again.

I install my own setup with [App Recipes](https://github.com/Jorl17/app-recipes), my personal tool that puts a whole modded game together from a recipe. You do not need it for this add-on.

## How it works

AppRecipes.ExplosionList.asi 1.0.0: keeps the explosion list of GTA San Andreas 1.0 US at its original address.

The game has its 16 explosions in a fixed array at 0xC88950 (CExplosion::aExplosions). With Explosions set in Open
Limit Adjuster, the array is somewhere else and the memory at 0xC88950 stays empty. Mods that read the original
address, such as [Explosion Shockwave](https://libertycity.net/files/gta-san-andreas/250771-explosion-shockwave-deafness-effect-mod.html), [Proper Shaders](https://www.patreon.com/djjr) and Alek's DualSense SA, then never see an explosion.

After the game updates its explosions, once per frame, we copy the first 16 to the original address. The game takes
the first free place for a new explosion, so an explosion is only missing from the copy when 16 others are active.
We read the address of the real array from the game code in every frame, because it can change when the array grows.

AppRecipes.ExplosionList.log, next to the .asi, has one line at the start and one for each new address.

## Addresses

What we read, call or change in `gta_sa.exe` 1.0 US, with the names from the source:

| Address | Name | |
|---|---|---|
| `0x736ACF` | `ADD_LIST` | add esi, <address of the array>, in CExplosion::AddExplosion |
| `0x73A365` | `UPDATE_CALL` | call CExplosion::Update, in CWeapon::UpdateWeapons |
| `0xC88950` | `ORIGINAL_LIST` |  |

## Build

`sh build.sh`, with the `bin` folder of [llvm-mingw](https://github.com/mstorsjo/llvm-mingw) (i686) in `PATH`.

## Licence

GNU General Public License, version 3, see [LICENSE](LICENSE). GTA San Andreas belongs to Rockstar Games, and the other mods to their authors. This project has no connection to them.
