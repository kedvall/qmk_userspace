# Sofle Choc notes

The key diagrams are in [keymap.svg](keymap.svg); run `./build_cheatsheets.py` after changing keymap.c to redraw it.

## Layers

| Layer  | Colemak-DH / QWERTY                | Miryoku    |
|--------|------------------------------------|------------|
| NAV    | hold right inner thumb             | hold Space |
| SYM    | hold left middle thumb             | hold Enter |
| NUM    | hold left inner thumb              | hold Bspc  |
| ADJUST | hold both inner thumbs (NUM + NAV) | hold Esc   |

On ADJUST, Shift + an RGB key runs it backwards.

## Keyboard

| Keys            | Does                                      |
|-----------------|-------------------------------------------|
| W + F           | Q (press together)                        |
| NAV + G         | Caps Word                                 |
| NAV + '         | Delete (Miryoku has Del on a thumb)       |
| Opt + letters   | type Colemak-DH, on the QWERTY base       |

## Tabs and panes

| Keys                | Does                           |
|---------------------|--------------------------------|
| Ctrl + Opt + N / O  | tab ← / →, any app             |
| Ctrl + Opt + E / I  | herdr pane ↓ / ↑               |
| Ctrl-B, then N / O  | herdr pane ← / →               |
| Ctrl-B, then NUM −  | herdr split                    |
| SYM + B             | Ctrl-B (Miryoku: hold O + B)   |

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
| Opt + − / +               | shrink / grow window (Colemak: both on NUM; Miryoku: − on NUM, + on SYM) |
| Opt + Shift + ;           | service mode, then Opt + Shift + N E I O: join (Miryoku: SYM + Opt + :) |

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
