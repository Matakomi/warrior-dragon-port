# Warrior Dragon — Windows port

The RPG **Warrior Dragon**, (c) Lumental 2000, running on current computers,
built from the original source. **It is free: if you paid for it, you were
scammed.** [Leia em português](README.md).

## Build

1. Install the Visual C++ Build Tools (2022 or newer).
2. Run `build.bat`. The game is `build\wdragon.exe`; `build\launcher.exe` picks
   mods and options before starting.

## Play

Arrows or WASD move; Ctrl, Enter, Space, Z or E confirm; Shift, Esc, X or
Backspace cancel. Xbox-style controllers work. F1 opens the options, F5 changes
the aspect ratio, F6 toggles widescreen, F7 cycles screen filters, Alt+Enter
toggles full screen. Everything the game saves stays in its own folder.

## What the port adds

The game is the 2000 one. Additions can be set in the options: resolution and
widescreen, screen filters, optional weather, game and text speed, colour
blindness aid, reduced flashing and shaking, extra fonts, English and
Portuguese, item descriptions in shops, and mods (images, audio, maps made with
[Tiled](https://www.mapeditor.org), translations). Run
`build\wdragon.exe -w --export` to get the original files as mod templates.

## Licence and credits

Noncommercial use only: see [LICENSE.md](LICENSE.md), [LICENCA.md](LICENCA.md)
and [CREDITOS.md](CREDITOS.md). The game data in `data\` belongs to Lumental and
is included with their permission.
