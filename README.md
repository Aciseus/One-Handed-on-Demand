# One Handed On Demand

By **Aciseus**

A small mod for GTA VI story mode. One key switches between holding your gun with **one hand** and with **two hands**, while you
carry it, aim and shoot. It uses only animations that are already in the game.

| Gun | One hand | Two hands |
|---|---|---|
| Rifle, sniper rifle, shotgun, submachine gun | Carried with the barrel up in the air at the shoulder, aimed and shot level at chest height with a bent elbow, pumped and reloaded with the same hand. The left arm hangs free | Aims over the sights and shoots with two hands, as in the normal game |
| Pistol, revolver, stun gun | Aims and shoots with the one-handed hip fire animation | Aims and shoots with two hands, also when you shoot without aiming |
| Heavy weapons (rocket launcher and so on), thrown weapons, melee | Not changed; the game has no one-handed poses for them | Not changed |

For rifles, sniper rifles, shotguns and submachine guns the mod uses the game's own one-handed set for long guns, the one for when the left hand carries something:

| Moment | Animations of the game |
|---|---|
| Standing, walking, running | `loco@normal@neutral@long_gun@1h_shldr_hi` |
| Aiming and shooting | `stand@hip_1h_close`, crouching `crouch@suppressive@long_gun` |
| Gun held up, reloading | `ready_1h@long_gun`, crouching `crouch@ready_1h@long_gun` |
| Pump of the pump shotgun | `shotgun@pumpaction_01@cocking@aim@single_handed` |

- The one-handed pump takes about 1.8 seconds per shot, much longer than with two hands. `ReloadOneHanded=0` pumps and reloads with both hands.
- The other shotguns load by themselves or are opened to load, so there is nothing to pump.
- A few guns that are loaded round by round are reloaded with both hands: the game has no one-handed animation for that. They are still
  carried, aimed and shot with one hand. Three of the four sniper rifles are among them; if they have a bolt, it is still worked with one hand.
- A reload is finished the way it was begun. If you press the key in the middle of one, it counts as soon as the reload is over.
- Lying down, both hands stay on the gun: the game has no one-handed poses for that.
- Next to a wall, a fence or a car the gun stays in one hand at chest height. The game would bring it to the shoulder there, with both hands.
- Small submachine guns use the game's one-handed poses for small guns.

Until you press the key for the first time everything is as in the normal game. If your left hand holds something for about half a
second, the gun is held with one hand without the key. Taking cover and shooting from a vehicle stay as in the normal game, with both
hands on a long gun. Only the player is
changed, not other people.

## The key

**F3**, to begin with. To use another one, open `OneHandedOnDemand.ini` with Notepad, change the line `Key=F3` and save, for example `Key=G`, `Key=Mouse4` or `Key=Ctrl+G`.
It works about a second later, without a restart.

## You need

- GTA VI build 1.0.2.1. On any other build the mod does nothing and says so in the log.
- A mod loader: VISE, or [ViceHook](https://github.com/0x000NULL/vicehook/releases) 0.29.2 or newer. One of them, not both. Neither is
  included.

## Install

1. Close the game.
2. Copy `OneHandedOnDemand.asi` and `OneHandedOnDemand.ini` into the folder your mod loader reads:

   | You use | Folder on VODKA | Log |
   |---|---|---|
   | VISE | `%LOCALAPPDATA%\VODKA\plugins` | `%LOCALAPPDATA%\VODKA\vise.log` |
   | ViceHook | `%LOCALAPPDATA%\VODKA\mods` | `ViceHook.log` in the same folder |

   With another launcher it is the folder your other `.asi` mods are in, not a `scripts` folder.
3. Start the game, take out a gun and press F3. There is no message on the screen; you see it on the gun.

To remove the mod, close the game and delete both files. It does not touch your save.

## Settings

In `OneHandedOnDemand.ini`. They are read again about a second after you save the file, also while you play.

| Setting | |
|---|---|
| `Key=F3` | Switches between one hand and two hands. A letter, a digit, `F1` to `F24`, `Num0` to `Num9`, `Mouse3` to `Mouse5`, `CapsLock`, `Tab`, `Insert`, `Home`, `PageUp` and so on, or a Windows key code such as `0x72`. Also with `Ctrl+`, `Shift+` or `Alt+` in front |
| `NormalKey=` | A key that puts everything back to how the normal game does it. Empty: none |
| `Start=Normal` | How it is when the game starts: `Normal`, `OneHand` or `TwoHands` |
| `ReloadOneHanded=1` | One hand, rifles, sniper rifles, shotguns and submachine guns: `0` reloads and pumps with both hands, as fast as in the normal game |
| `PistolsAimFromHip=1` | One hand: `0` raises pistols too when you aim, held with one hand, instead of the hip fire animation |
| `PistolsShootTwoHanded=1` | Two hands: `0` leaves shooting a pistol without aiming to the game, which does it with one hand |
| `WhenHandBusy=1` | `0`: something in the left hand changes nothing |
| `CarryOneHanded=1` | One hand: `0` uses one hand only while you aim or shoot, not while you carry the gun |

## The log

| The log says | Meaning |
|---|---|
| `One Handed On Demand 1.0.0 by Aciseus (built ...): running, key F3 ... ready ... ready ... ready ... ready ... ready ... ready` | Everything is in place |
| `switched to one hand`, `switched to two hands` | You pressed the key |
| `one hand while ...`, `one-handed poses while ...`, `left hand off the gun`, `aimed from the hip`, `shot with two hands` | The mod told the game so (written once each) |
| `one-handed poses while aiming (long gun, kind ...)`, `the game took poses ..., animation ...` | The one-handed pose was asked for, and the game used one |
| `carried in one hand, ... in the place of ...` | The way to walk and stand with the gun was changed to the game's one-handed one |
| `this person has no way to carry it in one hand ...` | The game did not have the one-handed carry ready; the gun stays in both hands while you carry it |
| `way to move ... left as it is` | A way to move that has nothing to do with a gun held in both hands |
| `one hand for step ... of the gun` | The game pumps or reloads with one hand |
| `the game loads gun ... only with both hands` | A gun without one-handed reload animations |
| `a movement for one hand between two weapon states`, `at a wall, the left arm stays down` | The mod used a one-handed animation where the game would have used both hands |
| `the game has no one-handed poses while ...` | Both hands stay on the gun in that moment |
| `both hands stay on the gun because of ...` | One hand was wanted, but both stayed on the gun for more than half a second. The line names the reason. Please send it with a bug report |
| `gun 0x...`, `left to the game in weapon state ...` | Which gun it was, and when the mod left it alone |
| `settings from ...` | The ini that is used. It should have the same name as the `.asi`; if there is none, another `OneHanded*.ini` next to it is taken |
| `there is a second copy of the mod` | Delete the file it names |
| `loaded plain ASI ... does not call it` | Not an error. VISE says it about every mod that is not made for VISE alone |
| `the hands are in use for ...` | The game itself is doing something with the hands, such as taking cover, and the mod leaves the pose alone |
| `NOT possible`, `not as expected` | Another mod has changed the same part of the game, or the game is a different version |
| `made for game build 1.0.2.1 ... Doing nothing` | Your game is another build |
| Nothing about One Handed On Demand | The file is in the wrong folder, or the mod loader does not load |

## Versions

- **1.0.0:** the first release.

## Build it yourself

Visual Studio 2022 or 2026 with the C++ workload, then `powershell -ExecutionPolicy Bypass -File src\build.ps1`.

Not affiliated with Rockstar Games or Take-Two Interactive. No game files are included. License: [LICENSE.md](LICENSE.md).
