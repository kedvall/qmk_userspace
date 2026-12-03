# Sofle Choc notes

The key diagrams are in [keymap.svg](keymap.svg). `./build.py` builds the firmware, redraws the diagrams and flashes
both halves (each on its own USB cable); `./build.py --no-flash` skips the flashing.

## Not on the diagram

- On QWERTY, Opt + letters type Colemak-DH, so Opt shortcuts (AeroSpace) are the same keys on both layouts.
- A "2× lock" key keeps that layer on until COLEMAK or QWERTY (on the same layer's top row) is double-tapped.
- TAP (plain QWERTY, for games or guests) has no layers and no way back: press reset on the plugged-in half (or
  replug) for the saved layout. Resetting the other half does nothing; only the plugged-in half runs the keymap.
- The far-right top key copies the last terminal command's output (herdr, `~/.config/herdr/copy-last-output.sh`).
- On MEDIA, Shift + an RGB key runs it backwards.

## Tabs and panes

| Keys                | Does                           |
|---------------------|--------------------------------|
| Ctrl + Opt + N / O  | tab ← / →, any app             |
| Ctrl + Opt + E / I  | herdr pane ↓ / ↑               |
| Ctrl-B, then N / O  | herdr pane ← / →               |
| Ctrl-B, then NUM −  | herdr split                    |
| hold O + B          | Ctrl-B (QWERTY: hold ; + B)    |

## AeroSpace

| Keys                      | Does                                                |
|---------------------------|-----------------------------------------------------|
| Opt + N E I O             | focus ← ↓ ↑ →                                       |
| Opt + Shift + N E I O     | move window ← ↓ ↑ →                                 |
| Opt + G / B               | next / previous window in workspace (QWERTY G / T) |
| Opt + key below           | go to workspace                                     |
| Opt + Shift + key below   | send window to workspace                            |
| NUM + Opt + 1–9           | extra workspaces                                    |
| Opt + Tab                 | previous workspace                                  |
| Opt + / or ,              | tiles or accordion layout                           |
| Opt + NUM − / SYM +       | shrink / grow window                                |
| SYM + Opt + :             | service mode, then Opt + Shift + N E I O: join      |

| DH | QWERTY | Main screen | DH | QWERTY | Vertical screen |
|----|--------|-------------|----|--------|-----------------|
| T  | F      | IDE         | P  | R      | console         |
| S  | D      | browser     | F  | E      | general         |
| R  | S      | tools       | W  | W      | Teams, Outlook  |
| A  | A      | spare       | Q  | Q      | Spotify         |

## PyCharm / CLion: Git

Opt + a letter mostly goes to AeroSpace (Opt + P is workspace P), so use these instead of clicking or of the Opt
mnemonics on dialog buttons.

| Keys              | Does                                                  |
|-------------------|-------------------------------------------------------|
| Cmd + K           | Commit window                                         |
| Cmd + Enter       | Commit (in the Commit window), Push (in the Push one) |
| Opt + Cmd + K     | Commit and Push (in the Commit window)                |
| Shift + Cmd + K   | Push window                                           |
| NAV + Z / X       | previous / next change in the file                    |
