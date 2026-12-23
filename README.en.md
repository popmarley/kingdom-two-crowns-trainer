<div align="center">

<img src="icon.png" width="96" alt="Program icon">

# Kingdom Two Crowns Trainer

[Türkçe](README.md) | **English**

A lightweight trainer for coins, gems and your mount, with an English and Turkish interface

![Platform](https://img.shields.io/badge/platform-Windows%2064--bit-0078D6)
![Version](https://img.shields.io/badge/version-1.6-F2B83B)
![Game](https://img.shields.io/badge/game-Steam%20version-1b2838)

[**Download the latest version**](https://github.com/popmarley/kingdom-two-crowns-trainer/releases/latest)

<img src="ekran-en.png" width="420" alt="Program window">

</div>

## Features

- **Coins and gems:** Tops up your purse to the amount you choose with a single key.
- **Mount speed:** Adjustable from 50% to 300%.
- **Unlimited stamina:** Turn your mount's endless stamina on or off with a single key.
- **Custom hotkeys:** Choose any key from F1 to F12. Your settings are saved.
- **English and Turkish:** Switch languages with the TR / EN button. The first launch follows your Windows language.
- **Sound feedback:** The volume can be adjusted or turned off.
- **Update check:** The window tells you when a new version is available.

## Requirements

| | |
|---|---|
| Operating system | **Windows only for now** (64-bit) |
| Game | Kingdom Two Crowns, Steam version |
| Permissions | **Administrator rights are required.** The program asks for them at startup |

macOS, Linux, Steam Deck and console versions are not supported.

## Installation

1. Download `KingdomTwoCrownsTrainer.exe` from the [Releases](https://github.com/popmarley/kingdom-two-crowns-trainer/releases/latest) page.
2. Open the file and choose **Yes** when Windows asks for administrator permission.
3. Start the game and enter an island. The hotkeys are ready when the window says "Game connected".

## Default hotkeys

| Key | Action |
|:---:|---|
| `F6` | Fill coins |
| `F7` | Fill gems |
| `F8` | Lower mount speed by 10% |
| `F9` | Raise mount speed by 10% |
| `F10` | Turn unlimited stamina on / off |

To change a hotkey, click it in the window and press the new key.

## FAQ

**Why does Windows or my antivirus show a warning?**
The program is not digitally signed, and it connects to the game from the outside. Both can trigger a warning. The source code is available on this page, so you can also build it yourself.

**Does it work in online co-op?**
It only affects your own character. Please let the person you play with know. At very high speeds, your character may appear to stutter on their screen.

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
| `hook.c` | Communication with the game |
| `r.rc`, `m.xml` | Program resources and manifest |

## File verification

SHA-256 of `KingdomTwoCrownsTrainer.exe`, version 1.6:

```
39641883fb6a4e86156a49dcaf1fd6df2a4b7238a3e25b4c650b3a5960763d1e
```

## Disclaimer

This is a fan-made project. It is not affiliated with the game's developer or publisher. Kingdom Two Crowns and all related rights belong to their respective owners. Use it at your own risk.

---

<div align="center">Developer: <a href="https://github.com/popmarley">Pop Marley</a></div>
