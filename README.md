# One Handed Hipfire

A small mod for GTA VI story mode. One key switches between holding your gun with **one hand** and with **two hands**, both while you
aim and while you shoot. It uses only animations that are already in the game.

| Gun | One hand | Two hands |
|---|---|---|
| Rifle, shotgun, submachine gun, sniper rifle | Aims and shoots with one hand; the left arm hangs free | Aims and shoots with two hands, as in the normal game |
| Pistol, stun gun | Aims and shoots with the one-handed hip fire animation | Aims and shoots with two hands, also when you shoot without aiming |
| Heavy weapons (rocket launcher and so on), thrown weapons, melee | Not changed; the game has no one-handed poses for them | Not changed |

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
3. Start the game, take out a gun, press F3 and aim.

To remove the mod, close the game and delete both files. It does not touch your save.

## Settings

In `OneHandedHipfire.ini`. They are read again about a second after you save the file, also while you play.

| Setting | |
|---|---|
| `Key=F3` | Switches between one hand and two hands. A letter, a digit, `F1` to `F24`, `Num0` to `Num9`, `Mouse3` to `Mouse5`, `CapsLock`, `Tab`, `Insert`, `Home`, `PageUp` and so on, or a Windows key code such as `0x72`. Also with `Ctrl+`, `Shift+` or `Alt+` in front |
| `NormalKey=` | A key that puts everything back to how the normal game does it. Empty: none |
| `Start=Normal` | How it is when the game starts: `Normal`, `OneHand` or `TwoHands` |
| `PistolsAimFromHip=1` | One hand: `0` lets pistols aim as usual |
| `LongGunsAimFromHip=0` | One hand: `1` makes the aim button fire long guns from the hip, instead of aiming with one hand |
| `PistolsShootTwoHanded=1` | Two hands: `0` leaves shooting a pistol without aiming to the game, which does it with one hand |
| `WhenHandBusy=1` | `0`: something in the left hand changes nothing |
| `Always=0` | One hand: `1` carries long guns with one hand too, not only while you aim or shoot |
| `ShowMessage=1` | `0`: no message when you press the key |

## The log

| The log says | Meaning |
|---|---|
| `One Handed Hipfire 1.1.0: running, key F3 ... ready ... ready ... ready` | Everything is in place |
| `the gun was held with one hand`, `aimed from the hip`, `shot with two hands` | It really happened in the game (written once each) |
| `NOT possible`, `not as expected` | Another mod has changed the same part of the game, or the game is a different version |
| `made for game build 1.0.2.1 ... Doing nothing` | Your game is another build |
| Nothing about One Handed Hipfire | The file is in the wrong folder, or the mod loader does not load |

## Versions

- **1.1.0:** the key switches between one hand and two hands, for aiming and for shooting. Pistols can shoot with two hands without aiming. The key in the ini can be
  a mouse button too, and have Ctrl, Shift or Alt with it. Changes in the ini work without a restart. `StartOn` is now `Start`.
- **1.0.0:** the first one.

## Build it yourself

Visual Studio 2022 or 2026 with the C++ workload, then `powershell -ExecutionPolicy Bypass -File src\build.ps1`.

Not affiliated with Rockstar Games or Take-Two Interactive. No game files are included. License: [LICENSE.md](LICENSE.md).
