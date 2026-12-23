# Warrior Dragon — Windows port

**English** · [Português](README.pt-BR.md)

The RPG **Warrior Dragon**, (c) Lumental 2000, running on current computers,
built from the original source code, with Lumental's permission. **It is free:
if you paid for it, you were scammed.**

**Linux and macOS versions are planned for the future.** For now, Windows only.

## Download

Get the zip from [Releases](../../releases), extract the folder and run
`wdragon.exe`. The program is not digitally signed: if Windows warns you, choose
**More info** and **Run anyway**.

## Build

1. Install the Visual C++ Build Tools (2022 or newer).
2. Run `build.bat`. The game is `build\wdragon.exe`; `build\launcher.exe` picks
   mods and options before starting.

## Play

| Action | Keyboard | Gamepad (Xbox layout) |
|---|---|---|
| Walk and choose | Arrows, WASD, number pad | d-pad or stick |
| Confirm, talk, open menu | Ctrl, Enter, Space, Z, E | A, X, Start |
| Cancel | Shift, Esc, X, Backspace | B, Y, Back |

`F1` options, `F5` aspect ratio, `F6` widescreen or 4:3, `F7` screen filter,
`Alt+Enter` full screen.

To quit, choose **Quit** on the title screen; during the game, the pause menu
has **Main menu**, which takes you there. The game does not save by itself.

Saves stay in the game's folder; nothing is written outside it.

There are three files, one per player, each with a name of up to 12 letters and
5 logs. A file can be continued, restarted, renamed or deleted.

## What the port adds

The game is the one from 2000. The additions can be set in the options:

- **Video:** window or full screen, resolution, widescreen up to 32:9, filters
  (sharp, bloom, scanlines, CRT TV, monitor, LCD) and weather (off by default).
- **Gameplay:** game and text speed, pause in the background.
- **Accessibility:** colour blindness aid, fewer flashes and less shaking, fonts
  (original, type 2, OpenDyslexic, Arial) and text box colour.
- **Languages:** English and Portuguese.
- Item descriptions in shops, chapter and date on each save, Ctrl and Esc in the
  menus, the choice to load your save when you die.

## Mods

Each mod is a folder inside `mods\`, next to the program. To see the names and
get the originals as templates:

```powershell
.\build\wdragon.exe -w --export
```

Copy from `build\export\` to `mods\my-mod\` only what you are going to change.

- **Images** (`png`, `bmp`, `jpg`, `gif`, `tif`): same size as the original.
- **Music** (`music_*`) and **sounds** (`sfx_*`): `wav`, `mp3`, `ogg`, `flac`,
  `m4a`, `wma`; music also in `s3m`.
- **Maps:** edit them in [Tiled](https://www.mapeditor.org), keeping their size
  and saving the layers as CSV.
- **Translations:** UTF-8 files in `lang\`.

`mods.log` says what was loaded.

## Layout

- `src\` — the original code, with changes marked `// port:`.
- `platform\` — new code for video, sound, input, menus, translation and mods.
- `data\` — the original game data.

Current limits: Windows only, 32-bit (x86).

## Licence and credits

Noncommercial use only: see [LICENSE.md](LICENSE.md), [LICENCA.md](LICENCA.md)
and [CREDITOS.md](CREDITOS.md). The game data in `data\` belongs to Lumental and
is included with their permission.
