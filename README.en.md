<div align="center">

<img src="icon.png" width="96" alt="Program icon">

# Kingdom Two Crowns Trainer

[Türkçe](README.md) | **English**

A lightweight trainer for coins, gems and your mount, with an English and Turkish interface

![Platform](https://img.shields.io/badge/platform-Windows%2064--bit-0078D6)
![Version](https://img.shields.io/badge/version-1.8-F2B83B)
![Game](https://img.shields.io/badge/game-Steam%20version-1b2838)

[**Download the latest version**](https://github.com/popmarley/kingdom-two-crowns-trainer/releases/latest)

<img src="ekran-en.png" width="760" alt="Program window">

</div>

## Features

- **Coins and gems:** Tops up your purse to the amount you choose with a single key.
- **Mount speed:** Adjustable from 50% to 300%.
- **Unlimited stamina:** Turn your mount's endless stamina on or off with a single key.
- **Instant build:** Construction and upgrades of walls, towers, the town center and more finish without waiting.
- **Achievements:** Shows the status and requirements of base game, Norse Lands and Dead Lands achievements, and unlocks the ones you pick.
- **Custom hotkeys:** Choose any key from F1 to F12. Your settings are saved.
- **English and Turkish:** Switch languages with the TR / EN button. The first launch follows your Windows language.
- **Sound feedback:** The volume can be adjusted or turned off.
- **Update check:** The window tells you when a new version is available.

## Requirements

| | |
|---|---|
| Operating system | **Windows only for now** (64-bit) |
| Game | Kingdom Two Crowns, Steam version |
| Permissions | Administrator rights are normally not needed. If the game runs as administrator, the trainer must too |

macOS, Linux, Steam Deck and console versions are not supported.

## Installation

1. Download `KingdomTwoCrownsTrainer.exe` from the [Releases](https://github.com/popmarley/kingdom-two-crowns-trainer/releases/latest) page.
2. Open the file. If it cannot connect to the game, close it, right-click the file and choose **Run as administrator**.
3. Start the game and enter an island. The hotkeys are ready when the window says "Game connected".

## Default hotkeys

| Key | Action |
|:---:|---|
| `F6` | Fill coins |
| `F7` | Fill gems |
| `F8` | Lower mount speed by 10% |
| `F9` | Raise mount speed by 10% |
| `F10` | Turn unlimited stamina on / off |
| `F11` | Turn instant build on / off |

To change a hotkey, click it in the window and press the new key.

## Achievements

While on an island, open the **Achievements** tab, press **Unlock** on the one you want and confirm. The game reports it to Steam through its own system. Your save file is not changed. **The trainer cannot undo an unlocked achievement.**

## FAQ

**Why does Windows or my antivirus show a warning?**
The program is not digitally signed, and it connects to the game from the outside. Both can trigger a warning. The source code is available on this page, so you can also build it yourself.

**Does it work in online co-op?**
Coins, gems, speed and stamina only affect your own character. Instant build applies to the whole island and only works for the host. Please let the person you play with know. At very high speeds, your character may appear to stutter on their screen.

**Can I get banned?**
The Steam page of Kingdom Two Crowns does not list VAC or any other anti-cheat. Still, no trainer can be guaranteed safe, and game bans are up to the developer. **Always close the trainer before playing a VAC-secured game such as CS2.** Achievements you unlock appear on your Steam profile with their date and time.

**Does it change the game files?**
No. Speed and stamina return to normal when you close the program.

**Does it connect to the internet?**
It reads the latest version number from GitHub once at startup. It never downloads files on its own.

**The game was updated and the trainer stopped working.**
Game updates can break compatibility. Check the Releases page for a new version, or report it under Issues.

## Building from source

On a system with mingw-w64 installed:

```sh
sh derle.sh
```

| File | Contents |
|---|---|
| `main.cpp` | Interface, hotkeys and update check |
| `basarim.h` | Achievement list |
| `hook.c` | Communication with the game |
| `r.rc`, `m.xml` | Program resources and manifest |

## File verification

SHA-256 of `KingdomTwoCrownsTrainer.exe`, version 1.8:

```
8fafeec180f93e3d5cac42578efa8ee88194612010184dd6b787004317d85a2e
```

## Disclaimer

This is a fan-made project. It is not affiliated with the game's developer or publisher. Kingdom Two Crowns and all related rights belong to their respective owners. Use it at your own risk.

---

<div align="center">Developer: <a href="https://github.com/popmarley">Pop Marley</a></div>
