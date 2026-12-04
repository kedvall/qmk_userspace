# Sofle Choc notes

The key diagrams are in [keymap.svg](keymap.svg). `./build.py` builds the firmware, redraws the diagrams and flashes
both halves (each on its own USB cable); `./build.py --no-flash` skips the flashing.

## Not on the diagram

- On QWERTY, Opt + letters type Colemak-DH, so Opt shortcuts (AeroSpace) are the same keys on both layouts.
- A "2× lock" key keeps that layer on until COLEMAK or QWERTY (on the same layer's top row) is double-tapped.
- TAP (plain QWERTY, for games or guests) has no layers and no way back: press reset on the plugged-in half (or
  replug) for the saved layout. Resetting the other half does nothing; only the plugged-in half runs the keymap.
- The far-right top key copies the last terminal command with its prompt and output (herdr,
  `~/.config/herdr/copy-last-output.sh`).
- On MEDIA, Shift + an RGB key runs it backwards.
- The KeyPeek app shows the keyboard on screen with the current layer and held keys; connect it with
  `keyboard_info.json`. The firmware only sends it anything while it's connected.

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

## PyCharm / CLion

Both IDEs use the same keymap, `kedvall` (in `~/Library/Application Support/JetBrains/<IDE>/keymaps`, kept in
chezmoi); quit the IDE before editing it. Keys marked † are ours, the rest are JetBrains' macOS defaults. The pattern:
Shift + Cmd works on the code, Ctrl + Cmd jumps somewhere or acts on the project, Ctrl + Opt handles tabs and splits.

### Tool windows

Digits are on NUM, so Cmd + a digit is: hold Space, hold Cmd on the right hand, digit on the left.

| Keys      | Window              | Keys      | Window    |
|-----------|---------------------|-----------|-----------|
| Cmd + 6 † | Project             | Cmd + 1 † | Run       |
| Cmd + 5 † | Changes             | Cmd + 2 † | Problems  |
| Cmd + 4 † | Merge Requests      | Cmd + 3   | Find      |
| Cmd + 0   | Commit              | Cmd + 7   | Structure |
| Cmd + 9   | Git (log, branches) | Cmd + 8 † | Debug     |

Cmd + T † opens the Terminal, and in the Terminal opens a new terminal tab. Shift + Esc hides the current tool window;
Shift + Cmd + F12 hides them all.

### Finding things

| Keys                      | Does                                                                   |
|---------------------------|------------------------------------------------------------------------|
| Shift, Shift              | Search Everywhere: files, classes, symbols, actions, settings          |
| Shift + Cmd + A           | find any action or setting by name (and see its key)                   |
| Shift + Cmd + O           | go to a file in the project                                            |
| Cmd + O / Opt + Cmd + O   | go to a class / a symbol                                               |
| Cmd + E                   | recent files                                                           |
| Shift + Cmd + E           | recent locations: code you viewed or edited, with a "changed only" box |
| Cmd + F12                 | outline of this file                                                   |
| Cmd + F / Shift + Cmd + F | find in this file / in the project (Shift + Cmd + R replaces)          |
| Cmd + G / Shift + Cmd + G | next / previous match of the last search                               |
| Ctrl + Cmd + O †          | open a project or a file from disk (File › Open)                       |

### Moving around the code

| Keys                    | Does                                                                     |
|-------------------------|--------------------------------------------------------------------------|
| Cmd + B (or Cmd-click)  | go to the definition; on a definition, list its usages                   |
| Opt + Cmd + B           | go to implementations (subclasses, overrides)                            |
| Opt + F7                | find usages, in the Find window                                          |
| Ctrl + Cmd + T †        | between a file and its test                                              |
| Ctrl + Cmd + Bspc †     | back to the last edit                                                    |
| mouse back / forward    | back / forward through places you've been (also Opt + Cmd + ← / →)       |
| Ctrl + Shift + ↑ / ↓    | previous / next function                                                 |
| F2 / Shift + F2         | next / previous error or warning                                         |

### Editing

| Keys                          | Does                                                                     |
|-------------------------------|--------------------------------------------------------------------------|
| Opt + Enter                   | quick fixes and suggestions for what's under the caret                   |
| Ctrl + T                      | refactor menu (rename, extract, inline, move...)                         |
| Shift + F6                    | rename everywhere                                                        |
| Opt + ↑ / ↓                   | select more / less: word, expression, line, block                        |
| Ctrl + G / Ctrl + Cmd + G     | add the next match to the selection / select every match                 |
| Shift + Cmd + ↑ / ↓ †         | add a caret above / below                                                |
| Opt + Shift + ↑ / ↓           | move the line up / down                                                  |
| Opt + Shift + Cmd + ↑ / ↓ †   | move the whole statement or block up / down                              |
| Cmd + D                       | duplicate the line or selection                                          |
| Cmd + /                       | comment / uncomment                                                      |
| Opt + Cmd + L                 | reformat                                                                 |
| Shift + Tab                   | unindent the line (Tab indents a selection)                              |
| Cmd + Bspc / Cmd + Del †      | delete to the start / end of the line                                    |
| Shift + Cmd + Bspc †          | delete the line                                                          |
| Shift + Cmd + Del †           | safe delete: checks for usages first                                     |
| Cmd + N †                     | new file or class here                                                   |
| Cmd + P                       | the arguments a call takes                                               |
| F1                            | documentation for what's under the caret                                 |

### Tabs and splits

| Keys                             | Does                                                                |
|----------------------------------|---------------------------------------------------------------------|
| Ctrl + Opt + N / O †             | previous / next tab                                                 |
| Ctrl + Tab                       | switcher: most recent files first; tap to flip between the last two |
| Shift + Cmd + T †                | reopen the closed tab                                               |
| Ctrl + Opt + J / Shift + J †     | split, moving / copying the tab to the new side                     |
| Ctrl + Opt + M / Shift + M †     | move / copy the tab to the other side, once there's a split         |
| Ctrl + Opt + U †                 | back to one side, keeping every tab                                 |
| Ctrl + Opt + Tab / Shift + Tab † | next / previous side                                                |

Ctrl + Opt + J can't split off a side's only tab (JetBrains' rule): use Shift + J for a copy instead. Shift + J always
adds another split, so only use it with one side.

### Git

Opt + a letter mostly goes to AeroSpace (Opt + P is workspace P), so use these instead of clicking or of the Opt
mnemonics on dialog buttons.

| Keys                    | Does                                                                     |
|-------------------------|--------------------------------------------------------------------------|
| Cmd + K                 | Commit window                                                            |
| Cmd + Enter             | Commit (in the Commit window), Push (in the Push one)                    |
| Opt + Cmd + K           | Commit and Push (in the Commit window)                                   |
| Shift + Cmd + K         | Push window                                                              |
| Shift + Cmd + B †       | compare this file with a branch                                          |
| Shift + Cmd + D †       | compare this file with another file (Cmd + D on two files in Project)    |
| NAV + Y / U †           | previous / next change (the keys above ↑ / ↓): in the file, or in a diff |
| Opt + Cmd + Z           | undo the change on these lines                                           |
| Ctrl + V                | VCS menu: history, blame, branches...                                    |
| Ctrl + Cmd + W †        | close the project                                                        |

### Running and debugging

| Keys                    | Does                                                                     |
|-------------------------|--------------------------------------------------------------------------|
| Ctrl + R / Ctrl + D     | run / debug the current configuration                                    |
| Ctrl + Opt + R / D      | pick a configuration, then run / debug it                                |
| Cmd + F8                | toggle a breakpoint                                                      |
| F8 / F7 / Shift + F8    | step over / into / out                                                   |
| F9                      | resume                                                                   |
