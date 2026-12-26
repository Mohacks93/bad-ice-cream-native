# Bad Ice Cream Native

**English** · [Español](README.es.md)

Play Nitrome’s **Bad Ice Cream** on Windows or Linux, solo or with a friend on the same keyboard. This unofficial C++20 and SDL3 port includes all 40 maps, widescreen rendering and local co-op. It runs offline without Flash, Ruffle or a separate SWF.

**[Download for Windows x64](https://github.com/Mohacks93/bad-ice-cream-native/releases/download/v0.1.0/Bad-Ice-Cream-Nativo-Windows-x64.zip)** · **[Download for Linux x86-64](https://github.com/Mohacks93/bad-ice-cream-native/releases/download/v0.1.0/Bad-Ice-Cream-Nativo-Linux-x86_64.tar.gz)** · [Release notes and checksums](https://github.com/Mohacks93/bad-ice-cream-native/releases/tag/v0.1.0)

![Level 36 in widescreen, with ice walls, bananas and enemies on both sides of the player](docs/Panoramica.png)

## Start playing

**Windows** — Extract the entire ZIP into a new folder, then open `BadIceCream.exe`.

**Linux** — Run these commands from your download folder. The prebuilt binary requires glibc 2.38 or later and a compatible libstdc++. You can also [build from source](native/README.md).

```sh
tar -xzf Bad-Ice-Cream-Nativo-Linux-x86_64.tar.gz
cd Bad-Ice-Cream-Nativo-Linux
./BadIceCream
```

If the game fails to start, check that the SDL3 library, `ui.bin`, `motion.bin`, `atlas.rgba` and the `audio` folder are next to the executable and come from the same release.

## Controls

| Action | Player 1 | Player 2 |
| --- | --- | --- |
| Move | Arrow keys | W A S D |
| Make or break ice | Space or Enter | F |

In solo play, either set of controls works. Use the mouse to navigate menus.

| Key | Action |
| --- | --- |
| Enter | Skip the intro or confirm |
| Esc | Go back or pause |
| P | Pause or resume |
| R | Restart the level |
| M | Toggle music |
| F3 | Show FPS |
| F11 | Toggle fullscreen |

Progress is stored in `scores.txt`. The usual locations are `~/.local/share/BIC/Native/` on Linux and `%APPDATA%\BIC\Native\` on Windows.

## Widescreen and frame rate

The camera uses the desktop resolution and shows more of the map on wider screens. Small maps keep their original walls and show snow beyond them.

The simulation runs at 30 steps per second. The renderer interpolates camera and character positions between steps. It targets 144 FPS during gameplay and 165 FPS during the intro, or the active refresh rate if higher. Actual performance depends on the system. The original sprite poses can last several frames.

Press F3 to check the frame rate. Run `Medir-FPS.sh` or `Medir-FPS.cmd` to log performance to `rendimiento.csv` in the game folder. This requires write access.

## Status and feedback

Version 0.1.0 is experimental. Animation timing, ice transparency, enemy paths and moving fruit can differ from the original. Online scores are disabled. Full playthroughs of all 40 levels in both modes are still pending.

[Report a bug](https://github.com/Mohacks93/bad-ice-cream-native/issues/new) with the version, OS, resolution, refresh rate, level, player count and steps to reproduce it. A short recording with F3 enabled helps diagnose animation issues.

[Build and test](native/README.md) · [Test results](native/tests/REPORT.md) · [Changelog](CHANGELOG.md) · [Credits and SDL3 license](CREDITS.md)
