# Sofle Choc notes

The key diagrams are in [keymap.svg](keymap.svg). `./build.py` builds the firmware, redraws the diagrams and flashes
both halves (each on its own USB cable); `./build.py --no-flash` skips the flashing.

## Layers

Both bases, Colemak-DH and QWERTY, share Miryoku's thumbs and layers.

| Layer  | Hold       |
|--------|------------|
| NAV    | Space      |
| SYM    | Enter      |
| NUM    | Bspc       |
| MEDIA  | Esc        |

On MEDIA, Shift + an RGB key runs it backwards.

## Keyboard

| Keys            | Does                                      |
|-----------------|-------------------------------------------|
| W + F           | Q (press together)                        |
| NAV + M (QWERTY H) | Caps Word; double-tap for Caps Lock    |
| MEDIA + F       | index-finger Shift (T/N, QWERTY F/J) off/on, saved; on to start with |
| Opt + letters   | type Colemak-DH, on the QWERTY base       |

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
| NAV + C / D       | previous / next change in the file                    |
