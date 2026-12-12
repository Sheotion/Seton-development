# ZENLESS PANEL — ZZZ mod menu (C++ / ImGui / DX11)

Self-contained DLL source. No external dependencies to clone —
ImGui 1.93 and MinHook 1.3.3 are bundled in `needing/`.

Layout (as requested):

```
┌────────────┬──────────────────────────────┐   ┌─────────────────────┐
│ PLY (rail) │  PLAYER                      │   │  Scene Explorer     │
│ WLD        │  content pane …              │   │  (own window,       │
│ VIS        │                              │   │   right edge of     │
│ FUN        │                              │   │   screen, full      │
│ SCR        │                              │   │   height)           │
│ SET        │                              │   │                     │
└────────────┴──────────────────────────────┘   └─────────────────────┘
   main panel (left icon rail = sections)         NOT part of the panel
```

* Sections on the LEFT rail: Player / World / Visuals / Fun / Scripts / Settings
  (rail labels are ASCII — add an icon font later if you want glyphs).
* Scene Explorer = separate window docked to the RIGHT edge of the screen,
  outside the panel. Toggle in Visuals → Tools or Settings.
* Config saved to `zzz_menu_config.json` (game cwd) on unload, loaded on init.
* Scripts section: save Lua snippets in-panel, export any of them as `.lua`
  via a real SaveFileDialog (PowerShell STA, no deps).

## Sections & features

- **Player** — God Mode, Invisible, Auto Parry, Auto Dodge, Multi Hit (+count),
  No Sprint CD, Infinite Assist, Speed, Element Changer (12 elements),
  Noclip (speed + alt speed + hotkeys), Character Modifier (Lv60/T6/S12/
  Unlock Agents/Outfits), Attack Pack (Dmg Mult, One-Shot, Instant SP,
  Instant Ult, Always Stun).
- **World** — Game Speed, Dumb/Freeze Enemies, Enemies Fight Each Other,
  Mob Vacuum (dist+interval), Kill Aura (range), Auto Skip (Cutscenes/Cosmic),
  Auto Dialogues, Instant Win (button + hotkey).
- **Visuals** — FPS Unlock/Target, UID Changer, FOV Changer, Scene Explorer toggle.
- **Fun** — Monster DB query/spawn/transform + trigger attack; Teleport to Quest (hotkey).
- **Scripts** — snippet manager with export.
- **Settings** — config note, save/reload, hotkey reset, master menu hotkey
  (default INSERT toggle), explorer window options.

## Build (Windows, MSVC — recommended)

```powershell
cmake -B build -A x64
cmake --build build --config Release
# -> build\Release\zzz_panel.dll
```

Requires Visual Studio 2019/2022 with C++ tools (cl in PATH or VS dev prompt).
CMake ≥ 3.20. Static CRT (/MT) is set via `CMAKE_MSVC_RUNTIME_LIBRARY`.

## Build (mingw-w64, if you prefer)

```powershell
g++ -std=c++20 -O2 -shared -o zzz_panel.dll ^
  dllmain.cpp menu.cpp hooks.cpp dex_explorer.cpp ^
  needing\imgui.cpp needing\imgui_draw.cpp needing\imgui_tables.cpp needing\imgui_widgets.cpp ^
  needing\imgui_impl_win32.cpp needing\imgui_impl_dx11.cpp ^
  needing\minhook_src\src\hook.c needing\minhook_src\src\buffer.c ^
  needing\minhook_src\src\trampoline.c needing\minhook_src\src\hde\hde64.c ^
  -I. -Ineeding -Ineeding\minhook_src\include ^
  -static -static-libgcc -static-libstdc++ ^
  -ld3d11 -ldxgi -lgdi32 -luser32 -lwinmm -limm32 -lole32 -loleaut32 -lshell32 -ladvapi32
```

(If your g++ treats the .c files as C++ and complains, that is fine for MinHook —
its sources are C/C++ compatible.)

## Inject

Any injector you use. `INSERT` toggles the panel, `END` unloads the DLL
(and saves `zzz_menu_config.json`).

## Offsets

All RVAs live in `offsets.h`, build `PE_TS_0x6AF9C756` (ZZZ, global-metadata
v23 dump — 100% blob coverage, FU subtable cracked). RVA `0x0` entries are
skipped safely by SafeHook until filled. Update them via your IDA/CE workflow
when the game updates.
