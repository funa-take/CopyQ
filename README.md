# CopyQ (fork)

This is a personal fork of [hluk/CopyQ](https://github.com/hluk/CopyQ),
an advanced clipboard manager with editing and scripting features. For
installation, configuration, and general usage, see the upstream
[README](https://github.com/hluk/CopyQ#readme) and
[documentation](https://copyq.readthedocs.io).

## Changes from upstream

- Fixed automatic paste (paste-on-select) silently failing on window
  managers with strict focus-stealing prevention (Marco/Metacity). CopyQ's
  window-activation code used `CurrentTime` for `XSetInputFocus` and the
  `_NET_ACTIVE_WINDOW` message, which such window managers can ignore as an
  untrusted timestamp; a real X server timestamp
  (`QX11Info::appTime()`) is used instead. The explicit `raise()` of the
  target window before pasting is also skipped, relying on the window
  manager to restore focus naturally instead of racing against it, and the
  paste key is no longer silently dropped when that focus restoration isn't
  detected in time.
  See branch [`fix/marco-focus-stealing-paste`](https://github.com/funa-take/CopyQ/tree/fix/marco-focus-stealing-paste).
  The explicit raise before pasting is now controlled by a new
  **Preferences > History > "Raise target window before pasting"** option
  (`activate_raises`, disabled by default) instead of being removed
  outright, so it can be re-enabled if needed on window managers that don't
  have this issue.
- Forced an explicit repaint when showing the main window to avoid stale
  window content being visible after remapping.

## Installing a prebuilt package

Prebuilt `.deb` packages for Debian/Ubuntu (and derivatives) are available on
the [Releases](https://github.com/funa-take/CopyQ/releases) page.
