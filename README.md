# atomsk-dwm

A dwm 6.8 X11 fallback session for an [Atomsk Shell](https://github.com/kristyancarvalho/atomsk) desktop. It installs as one pacman package, adds one SDDM session and follows the current wallpaper live.

## Install

```bash
paru -S i3lock-color
makepkg -sf
sudo pacman -U atomsk-dwm-*.pkg.tar.zst
```

`i3lock-color` comes from the AUR and replaces the `i3lock` package. Install it first, since `makepkg` cannot resolve AUR dependencies.

Pick **dwm (fallback)** in the SDDM session menu. SDDM remembers the last session, so select Hyprland again when going back.

Remove with `sudo pacman -R atomsk-dwm`. The package replaces `hyprism-dwm`, so installing it removes the old one and its `hyprism-dwm` session entry.

## Isolation

- Nothing is written to `~/.config`, to the Atomsk Shell tree or to SDDM configuration.
- Session state lives in `~/.cache/atomsk-dwm/`. The log is `session.log` there.
- The wallpaper is shared: the picker calls `atomsk-wallpaper`, so both sessions show the same image.

## Colors

The palette is always extracted from the wallpaper with Atomsk Shell's own extraction functions, even when Atomsk Shell is using a fixed preset. The preset is left untouched. Light and dark mode follow Atomsk Shell. Without Atomsk Shell or Matugen the session starts with a static palette.

`lib/watch` reapplies the wallpaper, Xresources and dunst colors whenever Atomsk Shell changes them, and signals dwm without restarting it.

## Display and notifications

The screen never blanks or powers off on its own. Notifications appear on the monitor under the pointer.

## Lock screen

The dwm lock screen shows a clock, the date and an unlock ring over a blurred copy of the wallpaper, using the wallpaper palette. The background covers every monitor. The clock and the ring appear on the external monitor, or on the built-in one when no external monitor is connected. It uses its own cached image and leaves the Hyprland lock screen untouched. If only the plain `i3lock` is available, the session still locks, showing the image without the clock and the themed ring.

## Keys

`Super` is the modifier.

| Keys | Action |
| --- | --- |
| `Super+Return` / `E` / `B` | Terminal, file manager, browser |
| `Super+R` | Launcher |
| `Super+K` / `Super+Alt+K` | Pick or randomize wallpaper |
| `Super+W` / `V` / `F` | Close, float, toggle bar |
| `Super+1..0` / `Super+Shift+1..0` | View or move to tag |
| `Super+S` / `Super+Shift+U` | Toggle or move to the scratch tag |
| `Super+Arrows` | Focus the window in that direction, on any monitor, and move the pointer to it |
| `Super+Tab` | Cycle focus |
| `Super+Ctrl+Arrows` | Move the window in that direction, on any monitor |
| `Super+Shift+Return`, `Super+I` / `D` | Promote to master, more or fewer masters |
| `Super+,` / `.` (add `Shift` to move) | Other monitor |
| `Super+Alt+Left/Right`, `Super+-` / `=` | Master width |
| `Super+Ctrl+-` / `=` | Gaps |
| `Super+Shift+Space` | Tile or monocle |
| `Super+L` / `M` / `Shift+L` | Lock, quit, power menu |
| `Super+Shift+E` | Reload theme |
| `Super+Shift+V` / `N`, `Ctrl+.` | Clipboard, network, emoji |
| `Super+Shift+S` / `F`, `Super+Ctrl+P` | Screenshot region or screen, color picker |
| `Super+Ctrl+S` | Night mode |

Not available here: pseudotile, screen recording, power saver toggle, touchpad gestures and vertical resize.

## Test without leaving Hyprland

```bash
makepkg -sf
tests/nested
```

## License

MIT. dwm keeps its own license.
