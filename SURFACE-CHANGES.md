# Surface — changes from Fanfare v1.814

Surface is a personal, non-commercial build of
[Fanfare](https://github.com/openrig-host/fanfare) (GPL-3.0). The upstream
project is unchanged; this file lists the local modifications so the source
stays in sync with the GPL requirement to publish changes.

## Branding
- Application/product name is **Surface** (`PRODUCT_NAME`, window title,
  About box, menus, first-run text). The internal CMake target is still
  `Fanfare`, and the data directory is still `%APPDATA%\Fanfare`, so existing
  songs, settings and presets keep working.
- New launcher/application icon (`Source/Resources/Surface_Icon.png`) and a
  matching splash badge.

## MIDI learn (the main fix)
- The CC Assignment Manager is now a **modeless** window instead of a
  `CallOutBox`. The old popup dismissed itself on any click outside it, so
  clicking a plugin knob closed the manager and its destructor disarmed learn
  before the CC arrived. This is why learn appeared to do nothing.
- Learn can filter by MIDI channel (`Learn Ch:`), so a CC from another
  controller/zone no longer binds by accident.
- `LAST CC` fills in the last CC seen even when learn is not armed.
- Replacing an existing CC mapping now says which control it replaced instead
  of silently overwriting it.
- Learned fader/mute/swap CCs are applied even while a mapping edit briefly
  holds the mapping lock (the audio thread no longer drops the message).

## Layout / window
- Aux-return columns no longer overlap the main strips when the window is
  short.
- Status bar segments drop by priority instead of overlapping and clipping the
  audio-device text.
- Scene overflow chip hides when there is no room instead of taking 0 width.
- Minimum window size lowered to 760×520.
- Windows: dark DWM border/caption colours remove the white 1 px frame around
  a maximised dark window.
- View menu: show/hide the tool rail, scene bar and status bar (persisted in
  `ui_settings.json`).
- **Live mode** (`Ctrl+L`): hides the tool rail/sidebar and collapses unused
  strips so the rack fills the window.

## Behaviour
- Single-instance: launching Surface again brings the existing window forward
  instead of opening a second copy.
- Reopens the last song on startup (`reopenLastSong`, `lastSongPath` in
  `ui_settings.json`).
- Cleaner exit: the window is removed from the desktop before teardown, with a
  watchdog fallback; the glitch log is capped at 2 MB.
- Strip menu: **Clear strip** unloads every plugin and CC mapping while keeping
  the strip name and colour.
- Stage Companion: mixer changes are pushed over WebSocket (previously
  `notifyMixerChanged()` was never called).
- IEM/click output falls back to FOH when the interface has fewer than four
  outputs, instead of silently dropping the click.

## Build
The upstream GitHub Actions workflow is unchanged apart from the artifact name
(`Surface-Windows`). No new dependencies.
