# One Handed Hipfire

A small mod for GTA VI story mode. One key switches between holding your gun with **one hand** and with **two hands**, while you
carry it, aim and shoot. It uses only animations that are already in the game.

| Gun | One hand | Two hands |
|---|---|---|
| Rifle, shotgun, submachine gun | Carried with one hand. The aim button points it from the hip with one hand; the left arm hangs free | Aims over the sights and shoots with two hands, as in the normal game |
| Sniper rifle | Carried with one hand; aiming and the scope stay as in the normal game | As in the normal game |
| Pistol, stun gun | Aims and shoots with the one-handed hip fire animation | Aims and shoots with two hands, also when you shoot without aiming |
| Heavy weapons (rocket launcher and so on), thrown weapons, melee | Not changed; the game has no one-handed poses for them | Not changed |

With a long gun you cannot aim over the sights with one hand: the game has only one pose for that, and it takes both hands. Press the key
to go back to two hands when you want to.

Until you press the key for the first time everything is as in the normal game. If your left hand holds something, the gun is held with
one hand without the key. Reloading, looking through a scope and shooting from a vehicle stay as in the normal game. Only the player is
changed, not other people.

## The key

**F3**, to begin with. To use another one, open `OneHandedHipfire.ini` with Notepad, change the line `Key=F3` and save, for example `Key=G`, `Key=Mouse4` or `Key=Ctrl+G`.
It works about a second later, without a restart.

## You need

- GTA VI build 1.0.2.1. On any other build the mod does nothing and says so in the log.
- A mod loader: VISE, or [ViceHook](https://github.com/0x000NULL/vicehook/releases) 0.29.2 or newer. One of them, not both. Neither is
  included.

## Install

1. Close the game.
2. Copy `OneHandedHipfire.asi` and `OneHandedHipfire.ini` into the folder your mod loader reads:

   | You use | Folder on VODKA | Log |
   |---|---|---|
   | VISE | `%LOCALAPPDATA%\VODKA\plugins` | `%LOCALAPPDATA%\VODKA\vise.log` |
   | ViceHook | `%LOCALAPPDATA%\VODKA\mods` | `ViceHook.log` in the same folder |

   With another launcher it is the folder your other `.asi` mods are in, not a `scripts` folder.
3. Start the game, take out a gun and press F3. There is no message on the screen; you see it on the gun.

To remove the mod, close the game and delete both files. It does not touch your save.

## Settings

In `OneHandedHipfire.ini`. They are read again about a second after you save the file, also while you play.

| Setting | |
|---|---|
| `Key=F3` | Switches between one hand and two hands. A letter, a digit, `F1` to `F24`, `Num0` to `Num9`, `Mouse3` to `Mouse5`, `CapsLock`, `Tab`, `Insert`, `Home`, `PageUp` and so on, or a Windows key code such as `0x72`. Also with `Ctrl+`, `Shift+` or `Alt+` in front |
| `NormalKey=` | A key that puts everything back to how the normal game does it. Empty: none |
| `Start=Normal` | How it is when the game starts: `Normal`, `OneHand` or `TwoHands` |
| `PistolsAimFromHip=1` | One hand: `0` lets pistols aim as usual |
| `PistolsShootTwoHanded=1` | Two hands: `0` leaves shooting a pistol without aiming to the game, which does it with one hand |
| `WhenHandBusy=1` | `0`: something in the left hand changes nothing |
| `CarryOneHanded=1` | One hand: `0` uses one hand only while you aim or shoot, not while you carry the gun |

## The log

| The log says | Meaning |
|---|---|
| `One Handed Hipfire 1.1.1: running, key F3 ... ready ... ready ... ready` | Everything is in place |
| `switched to one hand`, `switched to two hands` | You pressed the key |
| `one hand while carrying`, `one hand while aiming`, `aimed from the hip`, `shot with two hands` | The mod told the game so (written once each) |
| `gun 0x...`, `left to the game in weapon state ...` | Which gun it was, and when the mod left it alone, such as while reloading |
| `NOT possible`, `not as expected` | Another mod has changed the same part of the game, or the game is a different version |
| `made for game build 1.0.2.1 ... Doing nothing` | Your game is another build |
| Nothing about One Handed Hipfire | The file is in the wrong folder, or the mod loader does not load |

## Versions

- **1.1.1:** one hand did not show in the game, now it should: long guns are pointed from the hip with one hand instead of over the sights, the gun is carried with one
  hand too, and the mod's choice of hands counts more than the game's own. No more messages on the screen. `CarryOneHanded` is new;
  `LongGunsAimFromHip`, `Always` and `ShowMessage` are gone.
- **1.1.0:** the key switches between one hand and two hands, for aiming and for shooting. Pistols can shoot with two hands without aiming. The key in the ini can be
  a mouse button too, and have Ctrl, Shift or Alt with it. Changes in the ini work without a restart. `StartOn` is now `Start`.
- **1.0.0:** the first one.

## Build it yourself

Visual Studio 2022 or 2026 with the C++ workload, then `powershell -ExecutionPolicy Bypass -File src\build.ps1`.

Not affiliated with Rockstar Games or Take-Two Interactive. No game files are included. License: [LICENSE.md](LICENSE.md).
