<p align="center">
  <img src="docs/media/banner.jpg" alt="xbased" width="820">
</p>

<p align="center">
  <b>xbased Modern GUI: the original Xbox on your PC, with a refreshed dashboard.</b><br>
  A fork of <a href="https://github.com/crazyriddler/xbased">xbased</a> by <b>crazyriddler</b>, which is based on <a href="https://github.com/rfandango/xbased">xbased</a>.<br>
  Free and open source.
</p>

<p align="center">
  <a href="https://github.com/Prodigy488/xbased-modern-gui/releases/latest"><img src="https://img.shields.io/github/v/release/Prodigy488/xbased-modern-gui?style=for-the-badge&color=6fd12a&labelColor=0b1a06&label=download" alt="Download"></a>
  <img src="https://img.shields.io/badge/Windows-x64-6fd12a?style=for-the-badge&labelColor=0b1a06&logo=windows&logoColor=white" alt="Windows x64">
  <img src="https://img.shields.io/badge/Vulkan-renderer-6fd12a?style=for-the-badge&labelColor=0b1a06&logo=vulkan&logoColor=white" alt="Vulkan">
  <a href="COPYING"><img src="https://img.shields.io/badge/license-GPL--3.0-6fd12a?style=for-the-badge&labelColor=0b1a06" alt="GPL-3.0"></a>
</p>

<p align="center">
  <a href="#download">Download</a> ·
  <a href="#highlights">Highlights</a> ·
  <a href="#features">Features</a> ·
  <a href="#screenshots">Screenshots</a> ·
  <a href="#getting-started">Getting started</a> ·
  <a href="#building-from-source">Building</a> ·
  <a href="#credits">Credits</a>
</p>

> **About this fork.** This is an unofficial fork of [xbased](https://github.com/crazyriddler/xbased)
> by crazyriddler (itself based on [xbased](https://github.com/rfandango/xbased)), currently on
> upstream 1.0.76. It is not made or supported by the xbased project: please report problems with
> this build [here](https://github.com/Prodigy488/xbased-modern-gui/issues), not upstream. What it adds: 11 dashboard styles in 3 themes (Original Blades by default),
> an Insignia tab with the Setup Assistant, play time, Resume (auto-save when leaving a game),
> floating covers and 3D cases, a Homebrew tab with a store, an OG Dashboard tab, GPU and disk-size
> settings, Nearest and NVIDIA NIS upscaling, pause on focus loss, a keyboard/mouse/controller
> setup like the [xemu Modern GUI](https://github.com/Prodigy488/xemu-modern-gui)'s (mouse as a
> stick, WASD layouts, quick save buttons), and a check that skips discs that are not Xbox images.
> Its update check follows this fork's releases. GPL-3.0, like upstream.

<!-- trailer -->
https://github.com/user-attachments/assets/bf62adff-002a-4dc6-9b28-eee775181646

<p align="center"><sub>Trailer for upstream xbased · <a href="https://youtu.be/0Kq3bW7XKxI">Watch on YouTube</a> · <a href="https://github.com/crazyriddler/xbased/releases/download/v1.0/xbased-trailer-1080p60.mp4">Download in 1080p60</a></sub></p>
<!-- /trailer -->

---

**xbased** plays original Xbox games on a PC, and on an Xbox Series X|S in
Developer Mode. It also plays Sega Chihiro arcade games, from the arcade
board Sega built on the Xbox. It reimplements the Xbox kernel
and renders the NV2A graphics at a high level on Vulkan, the MCPX audio is
emulated accurately, and everything runs from a dashboard of its own made to
feel like a console. You don't need a BIOS, an MCPX ROM or a hard disk image.

## Highlights

What this build adds on top of upstream xbased, the big items first.

**Sharper pictures**
- **Automatic texture upscaling.** Real-ESRGAN comes in the download and upscales the textures a game uses 4x, in
  the background while you play. A new area sharpens a few seconds after you enter it and is sharp from the start
  the next time. A speed setting (Low, Medium, High) decides how much of the GPU it may take.
- **Cleaner movies.** Game cutscenes (FMV) are found automatically in any game and cleaned before they are scaled up:
  blocky compression noise is smoothed along the edges, flicker is calmed and the edges are made a little crisper.
  It works with FSR, NIS and sharpening.
- **HD texture packs.** Texture packs are loaded from PNG files, and a game's menu exports your upscaled textures as
  a zip you can share. Drop someone else's zip into the `texture packs` folder to install it.
- **SMAA, frame interpolation and sharpening.** A sharper anti-aliasing, a frame between each two for 30 fps games,
  and AMD's RCAS sharpening, all in Settings > Video.
- **Settings chosen for your PC.** The first start looks at the GPU and display and sets the render scale, filtering,
  anti-aliasing and texture upscaling to match.

**Games that work**
- **Autofix for stalled games.** A game that stops drawing is run again with another of the emulator's nine
  switches, and the one that gets it going is kept for that game.
- **Fixes for individual games.** 007: From Russia with Love has no glass-shard wedges or lights through walls,
  Jade Empire's focus mode keeps its colours, Soulcalibur II saves again, Marvel vs. Capcom 2 and Dr. Muto start,
  and Over the Hedge plays through its cutscenes.
- **Steel Battalion's controller.** The game's 40-button controller, levers and pedals are driven from your keyboard
  and gamepad.
- **Insignia setup, memory manager and xemu import.** Online play, saves with their icons, and xemu's saves brought
  across.

**Day to day**
- **Fast start-up.** The dashboard appears at once even with a big library and many texture dumps.
- **Updates inside the app.** A new release is offered as xbased starts and installs itself.
- **Linux AppImage** next to the Windows zip.

## Download

| Platform | File | |
|---|---|---|
| **Windows** 10/11 (x64) | `xbased-modern-gui-1.0.76.46-windows-x64.zip` | Unzip anywhere and run `xbased.exe`. Portable: everything stays in its folder. |
| **Linux** (x86-64) | `xbased-1.0.76.46-x86_64.AppImage` | `chmod +x` it and run it. Needs a Vulkan driver and glibc 2.38 or newer (Ubuntu 24.04, Fedora 39, Debian 13). |

Get it from **[Releases](https://github.com/Prodigy488/xbased-modern-gui/releases/latest)**.
The Linux AppImage starts, but it has not been run with a GPU or sound on Linux (it was
built without one). On an older distribution use the AppImage from
[upstream xbased](https://github.com/crazyriddler/xbased/releases/latest) or build this
source yourself (see [Building from source](#building-from-source)). There is no macOS build.

New builds are offered inside the app as it starts (Settings › Interface turns the check
off). People on upstream xbased or on an older build need to download this zip once by
hand; after that the updates come from this repository.

The Modern GUI features were written without a GPU to test on. The dashboard skins and the
NVIDIA NIS maths were checked on a CPU; the rest is built and reviewed but not run on real
hardware by the author. Please report anything odd.

You'll need a graphics card with Vulkan 1.1 or newer (1.3 works best), a CPU
with SSE4.1 and your own game images (ISO or XISO) dumped from discs you own.
A Chihiro game needs its GD-ROM dump (cue, gdi or CHD) with the game's MAME
zip beside it, or the game's extracted folder.
xbased doesn't include any copyrighted Xbox or Sega software. On the Xbox you need the
console in Developer Mode and a USB drive for your games.

## Features

<table>
<tr>
<td width="50%" valign="top">

### Like a console
- The dashboard is made to feel like a console, with 3D transitions and
  navigation sounds between its screens.
- Everything works with a gamepad, the keyboard or the mouse, and the button
  prompts change to match the one you're using.
- It runs in borderless full screen by default, at any resolution and DPI,
  on ultrawide and portrait screens too. On a 144 or 165 Hz monitor without
  G-Sync or FreeSync, full screen can switch to the monitor's highest mode
  that's a multiple of 60 Hz (Settings › Video › Full screen refresh), so
  every frame stays on screen for the same time.
- Overscan and crop hide a game's borders all round, or its sides and its top
  and bottom separately, for all games or for one. What's cut stays cut,
  also beside a 4:3 picture.
- You can quit from the gamepad, and it asks you to confirm first.
- When a new release comes out, xbased offers it as it starts and installs it
  by itself. You can turn the check off in Settings › Interface.

</td>
<td width="50%" valign="top">

### Your library
- Box art downloads by itself, and the discs' own title icons show up too.
- Big libraries with hundreds of games across many folders and drives load in
  the background. A counter shows how many have come in, you can play them
  as they appear, and the next time the list is back at once.
- You can search and filter by name, publisher, year and region, typing on the
  keyboard or on an on-screen keyboard with the gamepad. The list can be
  sorted by name (numbers first, then A to Z), publisher or year, and the
  triggers jump between letters (Z and C on the keyboard).
- There are three views, with large covers, small covers or icons with names.
  The View button or V switches between them.
- Favorites and the games you played last come first, and you can turn off
  either one.
- Time played and last played show on each game. They're kept with your
  favorites, hidden games and names in `playtime.txt`, next to `xbased.ini`,
  so a copy of that file backs them up.
- Each game has its own page where you can play, load a state, change its
  settings, patches and controls, rename it, pick your own cover, hide it or
  make a **desktop shortcut** that starts it straight away. That's handy for
  Steam and other front ends.
- It plays ISO, XISO and **CHD** images (made with `chdman createdvd` or
  `createcd`).
- A folder with a game's `default.xbe` and its files plays like the disc and
  shows up in the library like an image.
- With a PC drive that can read Xbox discs (the ones [GDOX](https://gdox.korze.org)
  supports) your original disc shows up first in Games. You can play it from
  the drive or copy it to your games folder as an XISO, checked once it's
  written. It's experimental and it isn't in the Xbox version.
- The memory manager shows your games' saves with their icons, and lets you
  export, import and delete them.
- It can bring in your saves from xemu and sign them again so the games accept
  them (Memory, Y).
- **Broad compatibility** with many games, inherited from xbased.
- **Autofix for stalled games**: a game that stops drawing for 25 seconds is
  run again with another setting (one of nine switches the emulator already
  has, picked by what the threads and the GPU are doing), and the one that
  gets it past the stall is kept in that game's settings. Cancel it from the
  menu or turn it off in Settings. Not yet run on real hardware.

</td>
</tr>
<tr>
<td valign="top">

### Picture
- **Internal resolution** up to 8x, aspect ratio, widescreen and video modes.
- **Cleaner movies (FMV)**: cutscene video is detected in any game and goes through an edge-preserving smoothing,
  a light blend with the previous frame and a gentle edge sharpening before the upscaler. It is on by default and works
  with FSR, NIS and sharpening; `debug.xbased.vidfx=0` turns it off.
- **FXAA**, **SMAA** (a sharper anti-aliasing for the higher render scales) and **anisotropic filtering** up to 16x.
- **Frame interpolation** (Settings > Video, off): for a game slower than the display (30 fps on 60 Hz, 60 fps on
  120 Hz and up), a frame between each two, from the motion between them. It delays the picture by half a frame.
- **Upscaling**: bilinear or AMD FSR 1.
- **Sharpening** (Settings > Video, off): low, medium or high, for a picture no upscaler sharpens (Bilinear or
  Nearest; FSR and NIS have their own).
- **Integer scaling** (Settings > Video, off): the picture a whole number of times the console's lines tall, with
  borders; with the Nearest upscaler every pixel is a clean square.
- **Texture packs** (Settings > Video, off): PNG files in `hle/textures/<title id>/` of your data folder are drawn
  in place of the game's textures, at any size. "Write the game's textures out" fills that folder's `dump/` with
  the game's own, each named by its hash: edit or upscale one, keep the name, and put it one folder up.
- **Automatic texture upscaling** (Settings > Video): the textures a game uses are upscaled 4x by
  [Real-ESRGAN](https://github.com/xinntao/Real-ESRGAN), which comes with xbased (the `realesrgan` folder; its
  licences are in it). It runs beside the game, a batch every few seconds, and a texture changes to its
  upscaled picture a few seconds after that is made: a new area sharpens while you are in it, and is sharp from
  the start the next time. "Upscale while playing too" off leaves it to after the game. It takes GPU time and video
  memory in the game. With it on, a game's disc is also read once for textures kept in the standard XPR
  containers, so those are upscaled without the game having shown them (many large games keep theirs another
  way, and are learned as you play).
- **HD texture packs to share**: a game's menu has "Export HD texture pack", which writes
  `texture packs/exported/<game> [<title id>] HD textures.zip`. To install one, put the zip into the
  `texture packs` folder and start xbased.
- **CRT filters**: soft scanlines, a classic TV, an arcade monitor.
- **Upscaling speed while playing**: Low, Medium or High, for how much GPU the texture upscaler may take beside the game.
- **Settings chosen for your PC**: the first start looks at the GPU and the display and sets the render scale,
  the filtering and the anti-aliasing to match (Settings > Video has a switch to choose them again).
- Every setting **global or per game**.

</td>
<td valign="top">

### Patches & mods
- Each game can have its own patches for 60 or 120 fps, widescreen, fixes and
  cheats, and you turn each one on or off. More than 160 widescreen, 60 fps
  and 480p patches come built in, along with a widescreen database for 90
  games that finds its patterns in your disc's executable.
- The Xbox scene's cheat files (.etm and .xbtf) for 500 games come with
  xbased, and their options show up in each game's Mods & patches. You can
  add your own to `cheats/<TITLE ID>/`.
- The frame rate can be set per game to Original, up to 30, up to 60, up to
  120 or unlocked, where the game allows it. Anything other than Original can
  break a game. Games that don't limit their own frame rate (they swap
  without waiting for the screen) keep the console's 60 at Original. An
  unlocked game is held to your monitor's refresh rate by default, and never
  under 60 (Settings › Video › Uncapped games' limit).
- Downloaded content and title updates you copy into
  `hdd/Partition1/TDATA/<title id>/` are signed for xbased when the game
  starts.
- IPS patches shared online go in `mods/<TITLE ID>/`, and they show up in
  the game's menu ([MODS.md](mods/README.md)).

</td>
</tr>
<tr>
<td valign="top">

### Save states & in-game menu
- **10 save-state slots per game**, with pictures.
- **In-game menu** with F1, or **Back + Start** / the **Guide** button on a
  gamepad: states, settings, controls, restart, back to the dashboard.
- **Shortcuts**: F5 quick save, F8 quick load, Tab fast forward, F2 pause,
  F12 screenshot (saved as PNG), F11 full screen; all configurable.

</td>
<td valign="top">

### Controls, online, languages
- **Steel Battalion's controller**: for Steel Battalion the first port gets the game's big controller (levers,
  pedals, 40 buttons, gear lever, tuner dial) and your keyboard and gamepad drive it (see below).
- **4 controller ports**: Automatic, any gamepad or the keyboard; remap every
  button, per game too; dead zone and vibration.
- **Sticks like the Xbox controller's**: a modern stick's circle reaches the
  Duke's full square, so diagonals register. Stick range and shape are set
  on a screen that shows both sticks live, the range games expect and the
  range yours reaches. Triggers get their own calibration screen too (dead
  zone and full press).
- **PAL games at 60 Hz**, as with the console's PAL-60 setting on; 50 Hz is
  an option, for all games or one.
- **Stereo or 5.1 surround**: the games' Dolby Digital mix, six channels
  out (Settings › Audio; stereo by default).
- **Online**: Insignia (the community's Xbox Live replacement), XLink Kai and
  System Link on your network.
- **Voice chat headset** (Settings > Audio, off; experimental): an Xbox Live Communicator in player 1's controller,
  with your PC's microphone and sound output, for games with voice chat (Insignia). Not tried with a game yet.
- **11 languages**, your system's by default. Games start in your language,
  or in English when the disc doesn't have it.

</td>
</tr>
</table>

## Reporting a problem

Send `xbased.log` (it is in the folder next to `xbased.exe`) together with what you saw, and which game. It now says
what a problem needs:

- **Stutter:** each hitch with its cause (the game's own CPU, the GPU, shader compiles, a late flip), the frame
  rate every 5 seconds, and the totals of the visibility-test waits ("report gate").
- **Late interrupts:** a vblank or GPU interrupt that reached the game late, and any interrupt handler that ran
  over 4 ms.
- **A crash or a freeze:** the last thing the game did, a hang report with the game's code, and the last line:
  `exit: the process is ending normally`, or the signal (abort, terminate) if the game was ended. A log that stops
  with neither was killed from outside.
- **Graphics:** a capture (F9) logs the draws, shaders and render targets of one frame.

## Screenshots

<table>
<tr>
<td width="50%"><img src="docs/media/dashboard.jpg" alt="Dashboard"><p align="center"><sub>The dashboard</sub></p></td>
<td width="50%"><img src="docs/media/library.jpg" alt="Library"><p align="center"><sub>Your library with box art</sub></p></td>
</tr>
<tr>
<td><img src="docs/media/game.jpg" alt="Game page"><p align="center"><sub>A game's page</sub></p></td>
<td><img src="docs/media/game-settings.jpg" alt="Per-game settings"><p align="center"><sub>Settings for one game</sub></p></td>
</tr>
<tr>
<td><img src="docs/media/patches.jpg" alt="Patches and mods"><p align="center"><sub>Patches and mods</sub></p></td>
<td><img src="docs/media/states.jpg" alt="Save states"><p align="center"><sub>Save states with pictures</sub></p></td>
</tr>
<tr>
<td><img src="docs/media/ingame-menu.jpg" alt="In-game menu"><p align="center"><sub>The in-game menu</sub></p></td>
<td><img src="docs/media/crt.jpg" alt="CRT filter"><p align="center"><sub>A CRT filter</sub></p></td>
</tr>
<tr>
<td><img src="docs/media/controls.jpg" alt="Controller ports"><p align="center"><sub>The 4 controller ports</sub></p></td>
<td><img src="docs/media/shortcuts.jpg" alt="Shortcuts"><p align="center"><sub>Keyboard shortcuts</sub></p></td>
</tr>
<tr>
<td><img src="docs/media/memory.jpg" alt="Memory manager"><p align="center"><sub>The memory manager</sub></p></td>
<td><img src="docs/media/online.jpg" alt="Online"><p align="center"><sub>Insignia, XLink Kai and System Link</sub></p></td>
</tr>
</table>

<p align="center"><img src="docs/media/chihiro.jpg" alt="Sega Chihiro games" width="100%"><br><sub>Sega Chihiro arcade games</sub></p>

<p align="center"><img src="docs/media/accessories.jpg" alt="Wheels, light guns and Steel Battalion" width="100%"><br><sub>Steering wheels, light guns and the Steel Battalion controller</sub></p>

<p align="center"><img src="docs/media/ultrawide.jpg" alt="Ultrawide" width="100%"><br><sub>The dashboard on a 21:9 screen</sub></p>

## Getting started

1. Download xbased Modern GUI from [Releases](https://github.com/Prodigy488/xbased-modern-gui/releases/latest):
   unzip it anywhere (Windows) or run the AppImage (Linux).
2. Start it: the dashboard opens. In **Games**, choose **Add games** (the last
   card, or A on an empty library) to open the file browser: go to the folder
   with your disc images and press X to add it, or A on a single image to add
   just that one. It works with a gamepad, the keyboard or the mouse, and
   lists every drive or mounted disk with its free space.
3. Choose a game in **Games**. Box art downloads automatically (it can be
   turned off).

Command line: `xbased <image.iso or .chd> [options]` starts a game directly; options
are the same as the settings files' lines (`scale=2`, `uncap`, `crt=2`,
`fullscreen=0`, `mod=<patch>`...). Settings are kept in `xbased.ini` (global)
and `games/<TITLE ID>.<version>.ini` (per game) beside the executable on
Windows, in `~/.local/share/xbased/` on Linux.

### Default keyboard controls

| Xbox | Key | Xbox | Key |
|---|---|---|---|
| A / B / X / Y | Space / Left Shift / Q / E | Left stick | W A S D |
| Black / White | C / Z | Right stick | I J K L |
| Left / right trigger | 1 / 3 | D-pad | Arrow keys |
| Start / Back | Enter / Backspace | Stick clicks | F / H |

F1 opens the menu, F5 saves a quick state and F8 loads it (Shift for slot 2).
Holding Tab fast forwards, F2 pauses, F12 takes a screenshot and F11 switches
full screen. On a gamepad, Back + Start or a tap of the Guide button opens the
menu, and Share takes a screenshot.

In Settings › Shortcuts you can set any of them to a key with Ctrl, Alt or
Shift, or on the controller to Guide plus a button, the touchpad or Share.
While you hold Guide, the game doesn't see the other button. The Xbox
controller doesn't have those buttons, so no game uses them. Controllers
without a Guide button can use Back plus a button instead. The game sees Back
pressed, but not the button that goes with it.

### Playing on Insignia

[Insignia](https://insignia.live) is the community's free replacement for Xbox
Live. Here's how to play on it.

1. In **Online**, set **Network** to **Insignia**, and its DNS is filled in
   for you.
2. Get Insignia's Setup Assistant disc image from
   [insignia.live](https://insignia.live/guide/connect), add it to your games
   like any other image and start it. It registers this console. Follow its
   steps and enter the code it shows on the website.
3. To create or recover your Xbox Live account you need the Xbox dashboard
   (version 5960). Put its files (`xboxdash.xbe` and its folders) in
   `hdd/Partition2` beside the executable, which is the hard disk's C: drive.
   Then open it from **Online** with **Xbox dashboard**, and in Xbox Live
   create a new account or recover the one you have.
4. Start a game that supports Xbox Live and sign in from its own Xbox Live
   menu.

The Insignia disc image doesn't go in `hdd/Partition2`, because you start it
as a game. Only the Xbox dashboard's files go there.

### Steel Battalion

Steel Battalion (title 43430002) only plays with its own controller: 40-odd buttons, two levers, a sight
stick, three pedals, a tuner dial and a gear lever. xbased gives the game that controller on port 1
(automatically for that title; `sbc=1` or `sbc=0` in the game's `games\<TITLE ID>.ini` forces it on or off,
for Line of Contact for one) and drives it from your keyboard and gamepad. The panel lamps the game lights
are not shown anywhere yet.

**Gamepad:** right stick aims, left stick left/right turns (the rotation lever), left stick down is the
middle pedal, LT / RT the left / right pedal, D-pad the sight stick, LB / RB gear down / up, A fire,
X main weapon, Y lock on, B sight change, Start start. **Hold Back** and the pad works the cockpit panel:
A ignition, B cockpit hatch, X mode select, Y monitor open/close, LB / RB tuner dial, and the five toggle
switches (a press flips one; the start-up has them flipped in this order): D-pad up, right, down, left, then
left stick click (filter control, oxygen supply, fuel flow rate, buffer material, VT location); right stick
click the extinguisher. The comms, washing and the other buttons are on the keyboard. (The quick-save combo on Back is off for this game: F5 / F8 save and load.)

**Keyboard (all of the controller):**

| Control | Key | Control | Key |
|---|---|---|---|
| Aiming lever | Arrow keys | Rotation lever | A / D |
| Sight change stick | I J K L | Sight change button | F |
| Left / middle / right pedal | Z / X / C | Gear lever up / down | Q / E |
| Tuner dial down / up | , / . | Fire / main weapon / lock on | Space / Left Shift / Left Ctrl |
| Cockpit hatch / ignition / start | R / T / Enter | Eject | Delete |
| Monitor open, map zoom, mode, sub monitor | 1 2 3 4 | Main zoom in / out | = / - |
| FSS, manipulator, line color | 5 6 7 | Washing, extinguisher, chaff | 8 9 0 |
| Tank detach, override, night scope | Insert, Home, Page Up | F1, F2, F3 | End, Page Down, ' |
| Weapon: main, sub, magazine | Y U O | Comm 1-5 | V B N M ; |
| Toggle switches (a press flips one) | P [ ] \ / | | |

This is the controller as the Xbox dev wiki describes it, tested here only with the controller's own USB
descriptors and reports in a host test, not with the game: if the game doesn't see it, or a lever or pedal
reads wrong, the log (`xbased.log`) has what the game reads from the controller as it changes ("the title reads buttons") and the lamps it lights ("lamps lit").

## Building from source

xbased builds with clang and CMake. The third-party sources are fetched at
pinned versions by `tools/fetch_deps.sh` into a `deps` folder beside the
repository:

```
<work>/
  xbased/      this repository
  deps/        third-party sources (tools/fetch_deps.sh)
  build/       build trees
```

The executable is built from the `xbased` target and named `xbased`.

### Windows (x64)

1. Install [MSYS2](https://www.msys2.org/) and open the **MSYS2 CLANG64** shell.
2. Install the toolchain:

   ```bash
   pacman -S --needed git mingw-w64-clang-x86_64-clang mingw-w64-clang-x86_64-lld \
     mingw-w64-clang-x86_64-cmake mingw-w64-clang-x86_64-ninja mingw-w64-clang-x86_64-python
   ```

3. Get the source, fetch the dependencies and build:

   ```bash
   git clone https://github.com/Prodigy488/xbased-modern-gui
   cd xbased-modern-gui
   tools/fetch_deps.sh
   cmake -S native -B ../build/win -G Ninja -DCMAKE_BUILD_TYPE=Release \
     -DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++
   cmake --build ../build/win --target xbased
   ```

`../build/win/xbased.exe` runs from the build folder (its fonts and mods are
copied beside it). It imports only system DLLs, so it runs on any Windows
10/11 x64 with a Vulkan driver. To make the release zip in `../dist`
(PowerShell): `tools\release\package_windows.ps1`

### Linux (x86-64)

1. Install the packages (Ubuntu/Debian; on other distributions, the same
   libraries' development packages):

   ```bash
   sudo apt install git clang lld cmake ninja-build pkg-config python3 zlib1g-dev \
     libx11-dev libxext-dev libxrandr-dev libxcursor-dev libxi-dev libxss-dev libxtst-dev libxfixes-dev \
     libxkbcommon-dev libwayland-dev wayland-protocols libegl-dev libgl-dev libdecor-0-dev \
     libdrm-dev libgbm-dev libasound2-dev libpulse-dev libpipewire-0.3-dev libudev-dev \
     libdbus-1-dev libibus-1.0-dev
   ```

2. Get the source, fetch the dependencies and build:

   ```bash
   git clone https://github.com/Prodigy488/xbased-modern-gui
   cd xbased-modern-gui
   tools/fetch_deps.sh
   cmake -S native -B ../build/linux -G Ninja -DCMAKE_BUILD_TYPE=Release \
     -DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++
   cmake --build ../build/linux --target xbased
   ```

`../build/linux/xbased` runs from the build folder. Settings, saves and states
go to `~/.local/share/xbased` (or beside the executable when a `portable.txt`
is there). SDL3 is linked statically; at run time the system needs glibc 2.35
or newer and a Vulkan driver (Mesa or the GPU vendor's). To make the AppImage
in `../dist`: `tools/release/package_linux.sh ../build/linux` (the release
one is built on Ubuntu 22.04, so it runs there and on newer distributions).

More options (link-time optimization, the dependencies' location) are in
[BUILDING.md](BUILDING.md).

## Credits

- **xbased Modern GUI** is a fork by **[Prodigy488](https://github.com/Prodigy488)**, made
  with Claude (Anthropic). It adds the dashboard styles, Insignia and Homebrew tabs, NVIDIA
  NIS upscaling (a port of [NVIDIA Image Scaling](https://github.com/NVIDIAGameWorks/NVIDIAImageScaling),
  MIT licence in [licenses/](licenses/)), SMAA anti-aliasing (the
  [reference implementation](https://github.com/iryoku/smaa) by Jimenez et al., MIT licence in
  [licenses/](licenses/)), frame interpolation, the input settings and the other changes
  listed [above](#download). Everything else is upstream's work, credited below.
- **xbased** by **[crazyriddler](https://github.com/crazyriddler)**, its creator
  and maintainer: the emulator for x86-64 Windows and Linux, the
  console-style dashboard and front end, the game fixes (Fable, The Thing,
  BloodRayne 2, NFL Fever 2004, Panzer Dragoon Orta and more), internal
  resolution up to 8x, 5.1 audio, the automatic updates and every release
  ([CHANGELOG.md](CHANGELOG.md)).
- Based on **[xbased](https://github.com/rfandango/xbased)**. Its README and
  changelog are in [docs/xbased](docs/xbased/).
- Box art from the [libretro-thumbnails](https://github.com/libretro-thumbnails)
  project. Interface font: Play (SIL Open Font License).
- SDL3, Zydis, libslirp, libchdr, xxHash, volk, Vulkan Memory Allocator, glslang,
  SPIRV-Reflect and the other components are listed in [LICENSE](LICENSE).
- On the Xbox, [SDL3-uwp](https://github.com/XboxEmulationHub/SDL3-uwp) runs
  SDL3 as a console app, and [Mesa](https://mesa3d.org)'s Dozen
  runs the Vulkan renderer over Direct3D 12.

## Thanks

xbased's cheat and patch database is the work of the Xbox community, and it's
here thanks to them.

- **The cheat makers of the Xbox scene**, xboxtrainers.net, Team Evox-T, Team
  Xored, Angelfly, k_away, Hitman, RoBoZeO, Falcon3, Thatguy, Xor and everyone
  else who made the .etm and .xbtf cheat files (known there as trainers) that
  EvolutionX, Avalaunch and XBMC4Xbox ran. The files come from the
  [Xbox Original ETM Trainers](https://archive.org/details/ETMTrainers)
  collection on the Internet Archive.
- **[XBMC4Xbox](https://github.com/Rocky5/XBMC4Xbox)** and Team Xored, whose
  trainer loader showed how those files run. xbased loads the same helper
  routines for .xbtf files.
- **[icup321](https://github.com/icup321/XboxGraphicalPatches)** and
  **[Slippy2k](https://github.com/Slippy2k/XboxGraphicalPatches)** for their
  widescreen, 60 fps and 480p patches, and the **OgXHD** widescreen
  database that comes with them.
- **[xemu](https://xemu.app)** and its [xdb](https://github.com/xemu-project/xdb)
  title database, which matched every patch to its game.
- **[raddad772](https://github.com/raddad772)**, who measured the audio chip on
  a retail console (xemu pull request
  [#3105](https://github.com/xemu-project/xemu/pull/3105)). The sound
  emulation follows those measurements for the HRTF taps and routing, the
  filters, the resampler, the volume curve, envelopes, LFOs and ramps.
- **[P1Login](https://github.com/P1Login)**, for testing on AMD hardware, for
  the logs and workarounds shared with other users, and for the help across
  many issues.
- **[linkmendez](https://github.com/linkmendez)**,
  **[RetroGamingX](https://github.com/RetroGamingX)**,
  **[JasonFyre2k](https://github.com/JasonFyre2k)**,
  **[osricen](https://github.com/osricen)**,
  **[GoodWall533](https://github.com/GoodWall533)**,
  **[Adad-G](https://github.com/Adad-G)**,
  **[ehw](https://github.com/ehw)**,
  **[Jakster-1](https://github.com/Jakster-1)** and
  **[rizaumami](https://github.com/rizaumami)**, for reporting issues week
  after week with their logs and pictures, trying the fixes and helping other
  users in their threads.
- Everyone who reports issues, tests games and shares saves and logs. That's
  how the games on the list got fixed.

## License

xbased is free software under the GNU General Public License, version 3 or
later ([COPYING](COPYING)). The third-party components keep their own
licenses ([LICENSE](LICENSE), [licenses/](licenses/)).

<sub>xbased is not affiliated with or endorsed by Microsoft. Xbox is a trademark
of Microsoft Corporation. Game names and box art shown here belong to their owners.</sub>
