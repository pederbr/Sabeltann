# Kaptein Sabeltann – Grusomme Gabriels forbannelse

Play Artplant's 2007 game on a modern Windows PC or an Apple Silicon Mac. No disc needed.

## Download

Get **Kaptein-Sabeltann.zip** from the [latest release](../../releases/latest) and unzip it.
Don't use the green "Code" button: that download doesn't include the game.

## Windows 10 / 11

1. Open the `windows` folder and double-click **install.cmd**.
   If Windows shows a blue warning, choose **More info → Run anyway**.
2. Say yes to the administrator prompt.
3. Start **Kaptein Sabeltann** from the desktop.

The first time, the game may say it is adjusting settings and ask you to restart it. Just start it again.

## Mac (Apple Silicon)

1. Install [Whisky](https://github.com/Whisky-App/Whisky/releases) into Applications. Open it once and let it finish its setup.
2. Open **Terminal**, type `zsh ` (with a space), drag `install.command` from the `mac` folder into the window, and press Enter.
3. Open **Kaptein Sabeltann** with Spotlight (⌘ + Space).

Keep Whisky installed: the game and your saves live in its "Kaptein Sabeltann" bottle.

## Update

Updating keeps your saves and settings, and doesn't reinstall the game. Quit the game first.

1. Download the [latest release](../../releases/latest) and unzip it.
   **Kaptein-Sabeltann-update.zip** is enough: it's small, because it leaves out the game itself.
2. **Windows:** double-click **update.cmd** in the `windows` folder.
   **Mac:** in Terminal, type `zsh ` (with a space), drag `update.command` from the `mac` folder into the window, and press Enter.

The updater also puts a copy of your saves in Documents, in "Kaptein Sabeltann saves".

## Play in a window, or change the keys

Everything is in the game's own menu bar. In full screen, move the mouse to the top of the screen to see it.
In a window, it's always there. Choose **Game → Settings**, or use the shortcuts under **View** and **Controls**.

- **Display:** choose full screen or a window, and how big the window is. The game restarts to use a new choice, so save first.
- **Controls:** click a key, then press the one you want. Each control can have two keys, and new keys work at once.
  WASD and the arrow keys both work from the start. The game's own menus always use the arrow keys, Enter and Space.

You can move and minimise the window, but not drag its edges, because the game crashes when its size changes.

| Control | Keys from the start |
| --- | --- |
| Walk and turn | Arrow keys, WASD |
| Action | Space |
| Switch item | Shift |

## Good to know

- Loading takes about half a minute on a Mac. "Laster inn…" is normal.
- The game shows "Pause" when its window isn't in front. Click it to continue.
- Whisky is no longer being developed, so a future macOS may stop the Mac version from working.

## How it works

The original `StartGame.exe` checks for the disc with SafeDisc, which Windows 10 and 11 no longer support.
The setup installs the original game and adds a small replacement launcher, `Sabeltann.exe`, that starts the
game with its own Director engine. `StartGame.exe` isn't changed.

The launcher (`src/launcher.c`) also handles the settings and draws the settings window. The game asks Windows which keys are down and how big the
desktop is through `Xtras/Iml32.dll`. The launcher answers those questions in memory, using
`%APPDATA%\Sabeltann2\options.ini`. No game files are changed for this.

On a Mac it also adds a copy of Wine's `dsound.dll` with a faster resampling loop, because the original
is too slow under Rosetta and makes the sound choppy. Wine is licensed under the LGPL; the source of the
change is in `src/dsound-fir.c` and `src/patch-dsound.py`.

It also speeds up loading. The game spends most of its loading time decoding MP3 sound in `Xtras/SWADCmpr.x32`,
using old floating-point code that is slow under Rosetta. The setup redirects those functions to the same code
recompiled with SSE2 (`src/lift-x87.py`, `src/patch-pe.py`). The original file is kept as `SWADCmpr.x32.original`.
Windows runs the old code at full speed, so it needs none of these fixes.

Finally, it makes the picture smoother. The game animates its characters on the CPU, in the 3D component packed inside
the launcher. The setup replaces that code (`src/skinning.c`) and the busiest vector maths with SSE2 versions. In testing,
the first level went from about 34 to 150 frames per second.

On Windows the setup instead fixes a startup crash. `Xtras/Shockwave 3D Asset.x32` copies the graphics driver's
path into a 260-byte buffer, but modern drivers can register paths that are much longer. The setup changes one byte
to make the buffer larger. The original file is kept as `Shockwave 3D Asset.x32.original`. The setup also points the
game's own shortcuts to `Sabeltann.exe`.

## Credits

The game is by Artplant and belongs to its rights holders. It is shared here with permission.
The icon uses the emblem from the game's intro (`src/make-icon.swift`).
