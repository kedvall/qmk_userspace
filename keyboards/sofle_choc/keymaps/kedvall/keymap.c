// Copyright 2026 Kanyon
// SPDX-License-Identifier: GPL-2.0-or-later
//
// Starting point: the Sofle Choc build-guide default layout (macOS flavour). Both bases, QWERTY and Colemak-DH, use
// Miryoku's thumbs and layers (https://github.com/manna-harbour/miryoku): each thumb taps for a key and holds for a
// layer, and a layer sits on the hand opposite the thumb that holds it. On every layer the free hand has Miryoku's
// extras: Boot and the layout switches on top, plain modifiers in the middle, layer locks below, all but the modifiers
// needing a double-tap so a stray press does nothing.
//
// Ctrl/Opt/Cmd/Shift are on the home row (hold the key), Shift also on the outer pinky keys. Hold a modifier on the
// hand opposite the key it goes with.
#include QMK_KEYBOARD_H
#include "dynamic_keymap.h"
#include "fnv.h"
#include "version.h" // QMK_BUILDDATE

enum layers {
    _QWERTY,  // the saved layout is stored as its layer number, so these two stay first: moved, an old saved number
    _COLEMAK, // would point at another layer
    _TAP,     // plain QWERTY, no hold actions (Miryoku's Tap); reset or replug to leave it
    _OPT_DH,  // QWERTY only, while Opt is held: letters send Colemak-DH (see post_process_record_user)
    _SYM,     // the held layers, in keymap.svg's order (build.py pairs these names with the keymaps below by position)
    _NUM,
    _NAV,
    _FUN,
    _MEDIA,
    _MOUSE,
    _BUTTON,
};

// The thumbs, the same on both bases. Flow Tap (config.h) makes Space a plain Space mid-typing, so it doesn't wait
// for the key to come up. The others don't get that: a symbol or digit right after a letter still needs the hold.
// The taps are Miryoku's mirrored, for Space under the right thumb; the layers stay on Miryoku's thumbs.
#define DEL_MED LT(_MEDIA, KC_DEL)
#define BSP_NAV LT(_NAV, KC_BSPC)
#define ENT_MOU LT(_MOUSE, KC_ENT)
#define TAB_SYM LT(_SYM, KC_TAB)
#define SPC_NUM LT(_NUM, KC_SPC)
#define ESC_FUN LT(_FUN, KC_ESC)
// The bottom-row pinkies hold BUTTON
#define Z_BTN   LT(_BUTTON, KC_Z)
#define SLS_BTN LT(_BUTTON, KC_SLSH)
// On each layer, the thumb that's holding it. It just falls through; the name labels that key in keymap.svg.
#define NAV_HLD _______
#define MOU_HLD _______
#define MED_HLD _______
#define NUM_HLD _______
#define SYM_HLD _______
#define FUN_HLD _______

// Home-row mods: tap for the letter, hold for the modifier. Mirrored on both hands: pinky Ctrl, ring Opt, middle
// Cmd, index Shift. QWERTY first, then Colemak-DH.
#define CTL_A   LCTL_T(KC_A)
#define OPT_S   LOPT_T(KC_S)
#define CMD_D   LCMD_T(KC_D)
#define SHFT_F  LSFT_T(KC_F)
#define SHFT_J  RSFT_T(KC_J)
#define CMD_K   RCMD_T(KC_K)
#define OPT_L   ROPT_T(KC_L)
#define CTL_SCN RCTL_T(KC_SCLN)
#define OPT_R   LOPT_T(KC_R)
#define CMD_S   LCMD_T(KC_S)
#define SHFT_T  LSFT_T(KC_T)
#define SHFT_N  RSFT_T(KC_N)
#define CMD_E   RCMD_T(KC_E)
#define OPT_I   ROPT_T(KC_I)
#define CTL_O   RCTL_T(KC_O)

// Double-tap keys (see the tap dances below the keymaps): Boot, the layouts, and layer locks, which keep a layer on
// until Base or Extra is double-tapped; also copy-last-output and the screenshot toolbar, which are easy to hit by
// accident. NAV's Caps key is one too: tap for Caps Word, double-tap for Caps Lock.
enum tap_dances {
    TD_CAPS, TD_BOOT, TD_BASE, TD_EXTRA, TD_TAP, TD_NAV, TD_MOUSE, TD_MEDIA, TD_NUM, TD_SYM, TD_FUN, TD_COPY, TD_SHOT,
};
#define CAPS_TD TD(TD_CAPS)
#define DT_BOOT TD(TD_BOOT)
#define DT_BASE TD(TD_BASE)   // COLEMAK, saved
#define DT_EXTR TD(TD_EXTRA)  // QWERTY, saved
#define DT_TAP  TD(TD_TAP)
#define DT_NAV  TD(TD_NAV)
#define DT_MOUS TD(TD_MOUSE)
#define DT_MED  TD(TD_MEDIA)
#define DT_NUM  TD(TD_NUM)
#define DT_SYM  TD(TD_SYM)
#define DT_FUN  TD(TD_FUN)

// Clipboard, the macOS shortcuts
#define U_UND   LCMD(KC_Z)
#define U_CUT   LCMD(KC_X)
#define U_CPY   LCMD(KC_C)
#define U_PST   LCMD(KC_V)
#define U_RDO   SCMD(KC_Z)

// VoiceInk's shortcut, in toggle mode: tap to start dictating, tap again to stop. Plain F18 does things in JetBrains
// IDEs, so it's sent with all four modifiers held, a combination nothing else binds.
#define VOICE   HYPR(KC_F18)
// Claude Code's voice input, bound to Hyper+V in ~/.claude/keybindings.json (see /voice). Claude Code doesn't
// recognise F-keys there (Hyper+F19 did nothing), and Hyper+V is bound nowhere else (Ghostty's Cmd+V needs exactly Cmd).
#define CLD_VOX HYPR(KC_V)
// Copies the previous terminal command's output: herdr runs ~/.config/herdr/copy-last-output.sh on Ctrl+Opt+Y, which
// a double-tap sends
#define CPY_OUT TD(TD_COPY)
// macOS's screenshot toolbar, Cmd+Shift+5 (area, window or screen, or a recording; it remembers the last area picked),
// on a double-tap. COLEMAK only: there ' is also where QWERTY has P, but on QWERTY this key is the only ' and ".
#define SCRNSHT TD(TD_SHOT)
// JetBrains Previous/Next Change, bound in the IDE keymap. Plain F7 is also Step Into while debugging.
#define CHG_PRV HYPR(KC_F6)
#define CHG_NXT HYPR(KC_F7)

#include "oled.c" // screens; uses the layer and key names above

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
/*
 * QWERTY. A modifier under a letter = hold that letter for the modifier; BUTTON under Z and / likewise.
 * ,-----------------------------------------.                    ,-----------------------------------------.
 * |  `   |   1  |   2  |   3  |   4  |   5  |                    |   6  |   7  |   8  |   9  |   0  |  `   |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |Voice |   Q  |   W  |   E  |   R  |   T  |                    |   Y  |   U  |   I  |   O  |   P  |CpyOut|
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |Claude| A Ctl| S Opt| D Cmd| F Sft|   G  |-------.    ,-------|   H  | J Sft| K Cmd| L Opt| ; Ctl|  '   |
 * |------+------+------+------+------+------| Mute  |    | Play  |------+------+------+------+------+------|
 * |Shift | Z Btn|   X  |   C  |   V  |   B  |-------|    |-------|   N  |   M  |   ,  |   .  | / Btn|Shift |
 * `-----------------------------------------/       /     \      \-----------------------------------------'
 *            |      |      | Del  | Bspc | /Enter /       \ Tab  \  |Space | Esc  |      |      |
 *            |      |      |MEDIA | NAV  |/ MOUSE/         \ SYM  \ | NUM  | FUN  |      |      |
 *            `----------------------------------'           '------''---------------------------'
 */
[_QWERTY] = LAYOUT(
    KC_GRV,  KC_1,    KC_2,    KC_3,    KC_4,    KC_5,                        KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_GRV,
    VOICE,   KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,                        KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,    CPY_OUT,
    CLD_VOX, CTL_A,   OPT_S,   CMD_D,   SHFT_F,  KC_G,                        KC_H,    SHFT_J,  CMD_K,   OPT_L,   CTL_SCN, KC_QUOT,
    KC_LSFT, Z_BTN,   KC_X,    KC_C,    KC_V,    KC_B,    KC_MUTE,   KC_MPLY, KC_N,    KC_M,    KC_COMM, KC_DOT,  SLS_BTN, KC_RSFT,
                      XXXXXXX, XXXXXXX, DEL_MED, BSP_NAV, ENT_MOU,   TAB_SYM, SPC_NUM, ESC_FUN, XXXXXXX, XXXXXXX
),
/*
 * COLEMAK - the DH variant: D and H move off the inner column to the bottom row, so the index fingers curl down
 * instead of stretching sideways. ' takes ;'s place, as in Miryoku; ; and : are on NUM and SYM.
 * ,-----------------------------------------.                    ,-----------------------------------------.
 * |  `   |   1  |   2  |   3  |   4  |   5  |                    |   6  |   7  |   8  |   9  |   0  |  `   |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |Voice |   Q  |   W  |   F  |   P  |   B  |                    |   J  |   L  |   U  |   Y  |   '  |CpyOut|
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |Claude| A Ctl| R Opt| S Cmd| T Sft|   G  |-------.    ,-------|   M  | N Sft| E Cmd| I Opt| O Ctl|ScrnSh|
 * |------+------+------+------+------+------| Mute  |    | Play  |------+------+------+------+------+------|
 * |Shift | Z Btn|   X  |   C  |   D  |   V  |-------|    |-------|   K  |   H  |   ,  |   .  | / Btn|Shift |
 * `-----------------------------------------/       /     \      \-----------------------------------------'
 *            |      |      | Del  | Bspc | /Enter /       \ Tab  \  |Space | Esc  |      |      |
 *            |      |      |MEDIA | NAV  |/ MOUSE/         \ SYM  \ | NUM  | FUN  |      |      |
 *            `----------------------------------'           '------''---------------------------'
 */
[_COLEMAK] = LAYOUT(
    KC_GRV,  KC_1,    KC_2,    KC_3,    KC_4,    KC_5,                        KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_GRV,
    VOICE,   KC_Q,    KC_W,    KC_F,    KC_P,    KC_B,                        KC_J,    KC_L,    KC_U,    KC_Y,    KC_QUOT, CPY_OUT,
    CLD_VOX, CTL_A,   OPT_R,   CMD_S,   SHFT_T,  KC_G,                        KC_M,    SHFT_N,  CMD_E,   OPT_I,   CTL_O,   SCRNSHT,
    KC_LSFT, Z_BTN,   KC_X,    KC_C,    KC_D,    KC_V,    KC_MUTE,   KC_MPLY, KC_K,    KC_H,    KC_COMM, KC_DOT,  SLS_BTN, KC_RSFT,
                      XXXXXXX, XXXXXXX, DEL_MED, BSP_NAV, ENT_MOU,   TAB_SYM, SPC_NUM, ESC_FUN, XXXXXXX, XXXXXXX
),
/*
 * TAP - plain QWERTY, every key a plain tap: no home-row mods, no layers. For games, which bind keys by their QWERTY
 * position (WASD), or for someone else typing. It has no way back by design: it isn't saved, so pressing reset on
 * the plugged-in half, or replugging, brings back the saved layout.
 */
[_TAP] = LAYOUT(
    KC_GRV,  KC_1,    KC_2,    KC_3,    KC_4,    KC_5,                        KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_GRV,
    VOICE,   KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,                        KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,    KC_BSPC,
    KC_ESC,  KC_A,    KC_S,    KC_D,    KC_F,    KC_G,                        KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN, KC_QUOT,
    KC_LSFT, KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,    KC_MUTE,   KC_MPLY, KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH, KC_RSFT,
                      XXXXXXX, XXXXXXX, KC_ESC,  KC_SPC,  KC_TAB,    KC_ENT,  KC_BSPC, KC_DEL,  XXXXXXX, XXXXXXX
),
/*
 * OPT_DH - on the QWERTY base, holding Opt (without Cmd) turns the letters into Colemak-DH. AeroSpace and herdr
 * bindings are Opt + a key position (focus on N E I O, workspaces on the left hand), and this keeps every position
 * sending the same letter on both layouts. Remove once QWERTY is gone.
 */
[_OPT_DH] = LAYOUT(
    _______, _______, _______, _______, _______, _______,                     _______, _______, _______, _______, _______, _______,
    _______, _______, _______, KC_F,    KC_P,    KC_B,                        KC_J,    KC_L,    KC_U,    KC_Y,    KC_QUOT, _______,
    _______, _______, OPT_R,   CMD_S,   SHFT_T,  _______,                     KC_M,    SHFT_N,  CMD_E,   OPT_I,   CTL_O,   _______,
    _______, _______, _______, _______, KC_D,    KC_V,    _______,   _______, KC_K,    KC_H,    _______, _______, _______, _______,
                      _______, _______, _______, _______, _______,   _______, _______, _______, _______, _______
),
/*
 * SYM - hold Tab. Every key is the one in the same place on NUM with Shift held, except the ( ) thumbs. Ctrl-B
 * (herdr) is the right pinky held + B.
 * ,-----------------------------------------.                    ,-----------------------------------------.
 * |      |      |      |      |      |      |                    |      |      |      |      |      |      |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |      |   {  |   &  |   *  |   (  |   }  |                    |      |COLMAK|QWERTY| Tap  | Boot |      |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |      |   :  |   $  |   %  |   ^  |   +  |-------.    ,-------|      | Shift| Cmd  | Opt  | Ctrl |      |
 * |------+------+------+------+------+------|       |    |       |------+------+------+------+------+------|
 * |      |   ~  |   !  |   @  |   #  |   |  |-------|    |-------|      |LkSYM |LkMOUS|      |      |      |
 * `-----------------------------------------/       /     \      \-----------------------------------------'
 *            |      |      |   (  |   )  | /  _   /       \ held \  |      |      |      |      |
 *            `----------------------------------'           '------''---------------------------'
 */
[_SYM] = LAYOUT(
    _______, _______, _______, _______, _______, _______,                     _______, _______, _______, _______, _______, _______,
    _______, KC_LCBR, KC_AMPR, KC_ASTR, KC_LPRN, KC_RCBR,                     XXXXXXX, DT_BASE, DT_EXTR, DT_TAP,  DT_BOOT, _______,
    _______, KC_COLN, KC_DLR,  KC_PERC, KC_CIRC, KC_PLUS,                     XXXXXXX, KC_RSFT, KC_RCMD, KC_ROPT, KC_RCTL, _______,
    _______, KC_TILD, KC_EXLM, KC_AT,   KC_HASH, KC_PIPE, _______,   _______, XXXXXXX, DT_SYM,  DT_MOUS, XXXXXXX, XXXXXXX, _______,
                      XXXXXXX, XXXXXXX, KC_LPRN, KC_RPRN, KC_UNDS,   SYM_HLD, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX
),
/*
 * NUM - hold Space. A numpad for the left hand, with . 0 - on the left thumbs.
 * ,-----------------------------------------.                    ,-----------------------------------------.
 * |      |      |      |      |      |      |                    |      |      |      |      |      |      |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |      |   [  |   7  |   8  |   9  |   ]  |                    |      |COLMAK|QWERTY| Tap  | Boot |      |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |      |   ;  |   4  |   5  |   6  |   =  |-------.    ,-------|      | Shift| Cmd  | Opt  | Ctrl |      |
 * |------+------+------+------+------+------|       |    |       |------+------+------+------+------+------|
 * |      |   `  |   1  |   2  |   3  |   \  |-------|    |-------|      |LkNUM |LkNAV |      |      |      |
 * `-----------------------------------------/       /     \      \-----------------------------------------'
 *            |      |      |   .  |   0  | /  -   /       \      \  | held |      |      |      |
 *            `----------------------------------'           '------''---------------------------'
 */
[_NUM] = LAYOUT(
    _______, _______, _______, _______, _______, _______,                     _______, _______, _______, _______, _______, _______,
    _______, KC_LBRC, KC_7,    KC_8,    KC_9,    KC_RBRC,                     XXXXXXX, DT_BASE, DT_EXTR, DT_TAP,  DT_BOOT, _______,
    _______, KC_SCLN, KC_4,    KC_5,    KC_6,    KC_EQL,                      XXXXXXX, KC_RSFT, KC_RCMD, KC_ROPT, KC_RCTL, _______,
    _______, KC_GRV,  KC_1,    KC_2,    KC_3,    KC_BSLS, _______,   _______, XXXXXXX, DT_NUM,  DT_NAV,  XXXXXXX, XXXXXXX, _______,
                      XXXXXXX, XXXXXXX, KC_DOT,  KC_0,    KC_MINS,   XXXXXXX, NUM_HLD, XXXXXXX, XXXXXXX, XXXXXXX
),
/*
 * NAV - hold Bspc: arrows on the right hand's four home keys, line and page movement below, Caps left of the arrows
 * (tap for Caps Word, double-tap for Caps Lock; a tap while Caps Lock is on turns it off). Above: Copy, Paste, Undo
 * (Shift + Undo is Redo), and JetBrains' next/previous change over ↓/↑. The right thumbs keep Enter, Bspc and Del. On
 * the left: Miryoku's extras (see the top of the file).
 * ,-----------------------------------------.                    ,-----------------------------------------.
 * |      |      |      |      |      |      |                    |      |      |      |      |      |      |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |      | Boot | Tap  |QWERTY|COLMAK|      |                    | Copy | Paste|ChgNxt|ChgPrv| Undo |      |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |      | Ctrl | Opt  | Cmd  | Shift|      |-------.    ,-------| Caps | Left | Down |  Up  | Right|      |
 * |------+------+------+------+------+------|       |    |       |------+------+------+------+------+------|
 * |      |      |      |LkNUM |LkNAV |      |-------|    |-------|Insert| Home | PgDn | PgUp | End  |      |
 * `-----------------------------------------/       /     \      \-----------------------------------------'
 *            |      |      |      | held | /       /       \Enter \  | Bspc | Del  |      |      |
 *            `----------------------------------'           '------''---------------------------'
 */
[_NAV] = LAYOUT(
    _______, _______, _______, _______, _______, _______,                     _______, _______, _______, _______, _______, _______,
    _______, DT_BOOT, DT_TAP,  DT_EXTR, DT_BASE, XXXXXXX,                     U_CPY,   U_PST,   CHG_NXT, CHG_PRV, U_UND,   _______,
    _______, KC_LCTL, KC_LOPT, KC_LCMD, KC_LSFT, XXXXXXX,                     CAPS_TD, KC_LEFT, KC_DOWN, KC_UP,   KC_RGHT, _______,
    _______, XXXXXXX, XXXXXXX, DT_NUM,  DT_NAV,  XXXXXXX, _______,   _______, KC_INS,  KC_HOME, KC_PGDN, KC_PGUP, KC_END,  _______,
                      XXXXXXX, XXXXXXX, XXXXXXX, NAV_HLD, XXXXXXX,   KC_ENT,  KC_BSPC, KC_DEL,  XXXXXXX, XXXXXXX
),
/*
 * FUN - hold Esc. F-keys for the left hand, laid out like NUM's numpad (F10-F12 where NUM has ` ; [), with Print
 * Screen, Scroll Lock and Pause beside them; App, Space and Tab on the left thumbs.
 * ,-----------------------------------------.                    ,-----------------------------------------.
 * |      |      |      |      |      |      |                    |      |      |      |      |      |      |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |      | F12  |  F7  |  F8  |  F9  |PrtSc |                    |      |COLMAK|QWERTY| Tap  | Boot |      |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |      | F11  |  F4  |  F5  |  F6  |ScrLk |-------.    ,-------|      | Shift| Cmd  | Opt  | Ctrl |      |
 * |------+------+------+------+------+------|       |    |       |------+------+------+------+------+------|
 * |      | F10  |  F1  |  F2  |  F3  |Pause |-------|    |-------|      |LkFUN |LkMED |      |      |      |
 * `-----------------------------------------/       /     \      \-----------------------------------------'
 *            |      |      | App  |Space | / Tab  /       \      \  |      | held |      |      |
 *            `----------------------------------'           '------''---------------------------'
 */
[_FUN] = LAYOUT(
    _______, _______, _______, _______, _______, _______,                     _______, _______, _______, _______, _______, _______,
    _______, KC_F12,  KC_F7,   KC_F8,   KC_F9,   KC_PSCR,                     XXXXXXX, DT_BASE, DT_EXTR, DT_TAP,  DT_BOOT, _______,
    _______, KC_F11,  KC_F4,   KC_F5,   KC_F6,   KC_SCRL,                     XXXXXXX, KC_RSFT, KC_RCMD, KC_ROPT, KC_RCTL, _______,
    _______, KC_F10,  KC_F1,   KC_F2,   KC_F3,   KC_PAUS, _______,   _______, XXXXXXX, DT_FUN,  DT_MED,  XXXXXXX, XXXXXXX, _______,
                      XXXXXXX, XXXXXXX, KC_APP,  KC_SPC,  KC_TAB,    XXXXXXX, XXXXXXX, FUN_HLD, XXXXXXX, XXXXXXX
),
/*
 * MEDIA - hold Del: RGB on top, volume and tracks on the home row, Stop/Play/Mute on the right thumbs, and the
 * screenshot key where COLEMAK has it, so QWERTY gets it too. Shift + an RGB key runs it backwards. Prev/Next are
 * the macOS media keys: tap to skip, hold to seek (the other kind seeks in Spotify on local files).
 * ,-----------------------------------------.                    ,-----------------------------------------.
 * |      |      |      |      |      |      |                    |      |      |      |      |      |      |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |      | Boot | Tap  |QWERTY|COLMAK|      |                    |RGBTog|Effect| Hue+ | Sat+ | Bri+ |      |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |      | Ctrl | Opt  | Cmd  | Shift|      |-------.    ,-------|      | Prev | Vol- | Vol+ | Next | Shot |
 * |------+------+------+------+------+------|       |    |       |------+------+------+------+------+------|
 * |      |      |      |LkFUN |LkMED |      |-------|    |-------|      |      |      |      |      |      |
 * `-----------------------------------------/       /     \      \-----------------------------------------'
 *            |      |      | held |      | /       /       \ Stop \  | Play | Mute |      |      |
 *            `----------------------------------'           '------''---------------------------'
 */
[_MEDIA] = LAYOUT(
    _______, _______, _______, _______, _______, _______,                     _______, _______, _______, _______, _______, _______,
    _______, DT_BOOT, DT_TAP,  DT_EXTR, DT_BASE, XXXXXXX,                     RM_TOGG, RM_NEXT, RM_HUEU, RM_SATU, RM_VALU, _______,
    _______, KC_LCTL, KC_LOPT, KC_LCMD, KC_LSFT, XXXXXXX,                     XXXXXXX, KC_MRWD, KC_VOLD, KC_VOLU, KC_MFFD, SCRNSHT,
    _______, XXXXXXX, XXXXXXX, DT_FUN,  DT_MED, XXXXXXX, _______,   _______, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, _______,
                      XXXXXXX, XXXXXXX, MED_HLD, XXXXXXX, XXXXXXX,   KC_MSTP, KC_MPLY, KC_MUTE, XXXXXXX, XXXXXXX
),
/*
 * MOUSE - hold Enter: the pointer on the right hand's home keys, the scroll wheel below, buttons on the right thumbs
 * (right, left, middle click), clipboard above.
 * ,-----------------------------------------.                    ,-----------------------------------------.
 * |      |      |      |      |      |      |                    |      |      |      |      |      |      |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |      | Boot | Tap  |QWERTY|COLMAK|      |                    | Redo | Paste| Copy | Cut  | Undo |      |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |      | Ctrl | Opt  | Cmd  | Shift|      |-------.    ,-------|      | Ms ← | Ms ↓ | Ms ↑ | Ms → |      |
 * |------+------+------+------+------+------|       |    |       |------+------+------+------+------+------|
 * |      |      |      |LkSYM |LkMOUS|      |-------|    |-------|      | Wh ← | Wh ↓ | Wh ↑ | Wh → |      |
 * `-----------------------------------------/       /     \      \-----------------------------------------'
 *            |      |      |      |      | / held /       \RClick\  |LClick|MClick|      |      |
 *            `----------------------------------'           '------''---------------------------'
 */
[_MOUSE] = LAYOUT(
    _______, _______, _______, _______, _______, _______,                     _______, _______, _______, _______, _______, _______,
    _______, DT_BOOT, DT_TAP,  DT_EXTR, DT_BASE, XXXXXXX,                     U_RDO,   U_PST,   U_CPY,   U_CUT,   U_UND,   _______,
    _______, KC_LCTL, KC_LOPT, KC_LCMD, KC_LSFT, XXXXXXX,                     XXXXXXX, MS_LEFT, MS_DOWN, MS_UP,   MS_RGHT, _______,
    _______, XXXXXXX, XXXXXXX, DT_SYM,  DT_MOUS, XXXXXXX, _______,   _______, XXXXXXX, MS_WHLL, MS_WHLD, MS_WHLU, MS_WHLR, _______,
                      XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, MOU_HLD,   MS_BTN2, MS_BTN1, MS_BTN3, XXXXXXX, XXXXXXX
),
/*
 * BUTTON - hold Z or / (the bottom-row pinkies): clipboard on both hands' top and bottom rows, plain modifiers on the
 * home rows, mouse buttons on the thumbs. Use the hand opposite the pinky you're holding.
 * ,-----------------------------------------.                    ,-----------------------------------------.
 * |      |      |      |      |      |      |                    |      |      |      |      |      |      |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |      | Undo | Cut  | Copy | Paste| Redo |                    | Redo | Paste| Copy | Cut  | Undo |      |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |      | Ctrl | Opt  | Cmd  | Shift|      |-------.    ,-------|      | Shift| Cmd  | Opt  | Ctrl |      |
 * |------+------+------+------+------+------|       |    |       |------+------+------+------+------+------|
 * |      | Undo | Cut  | Copy | Paste| Redo |-------|    |-------| Redo | Paste| Copy | Cut  | Undo |      |
 * `-----------------------------------------/       /     \      \-----------------------------------------'
 *            |      |      |MClick|LClick| /RClick/       \RClick\  |LClick|MClick|      |      |
 *            `----------------------------------'           '------''---------------------------'
 */
[_BUTTON] = LAYOUT(
    _______, _______, _______, _______, _______, _______,                     _______, _______, _______, _______, _______, _______,
    _______, U_UND,   U_CUT,   U_CPY,   U_PST,   U_RDO,                       U_RDO,   U_PST,   U_CPY,   U_CUT,   U_UND,   _______,
    _______, KC_LCTL, KC_LOPT, KC_LCMD, KC_LSFT, XXXXXXX,                     XXXXXXX, KC_RSFT, KC_RCMD, KC_ROPT, KC_RCTL, _______,
    _______, U_UND,   U_CUT,   U_CPY,   U_PST,   U_RDO,   _______,   _______, U_RDO,   U_PST,   U_CPY,   U_CUT,   U_UND,   _______,
                      XXXXXXX, XXXXXXX, MS_BTN3, MS_BTN1, MS_BTN2,   MS_BTN2, MS_BTN1, MS_BTN3, XXXXXXX, XXXXXXX
),
};

// Acts on every tap rather than after the double-tap window, so Caps Word starts at once. The second tap swaps it for
// Caps Lock; a single tap while Caps Lock is on turns that off instead.
static void caps_tap(tap_dance_state_t *state, void *user_data) {
    bool caps_lock = host_keyboard_led_state().caps_lock;
    if (state->count == 1) {
        if (caps_lock) {
            tap_code(KC_CAPS);
        } else {
            caps_word_toggle();
        }
    } else if (state->count == 2 && !caps_lock) {
        caps_word_off();
        tap_code(KC_CAPS);
    }
}

static void boot_tap(tap_dance_state_t *state, void *user_data) {
    if (state->count == 2) reset_keyboard();
}

// Makes the layer in user_data the base layer on a double-tap. The two layouts are saved, so they survive a replug;
// TAP and the layer locks aren't, so a replug undoes them.
static void base_tap(tap_dance_state_t *state, void *user_data) {
    if (state->count != 2) return;
    uint8_t layer = (uintptr_t)user_data;
    if (layer == _QWERTY || layer == _COLEMAK) {
        set_single_persistent_default_layer(layer);
    } else {
        set_single_default_layer(layer);
    }
}

#define BASE_TAP(layer) { .fn = {NULL, base_tap, NULL, NULL}, .user_data = (void *)(uintptr_t)(layer) }

// Sends the shortcut in user_data on the second tap, straight away rather than after the double-tap window
static void shortcut_tap(tap_dance_state_t *state, void *user_data) {
    if (state->count == 2) tap_code16((uintptr_t)user_data);
}

#define SHORTCUT_TAP(kc) { .fn = {shortcut_tap, NULL, NULL, NULL}, .user_data = (void *)(uintptr_t)(kc) }

tap_dance_action_t tap_dance_actions[] = {
    [TD_CAPS]  = ACTION_TAP_DANCE_FN_ADVANCED(caps_tap, NULL, NULL),
    [TD_BOOT]  = ACTION_TAP_DANCE_FN(boot_tap),
    [TD_BASE]  = BASE_TAP(_COLEMAK),
    [TD_EXTRA] = BASE_TAP(_QWERTY),
    [TD_TAP]   = BASE_TAP(_TAP),
    [TD_NAV]   = BASE_TAP(_NAV),
    [TD_MOUSE] = BASE_TAP(_MOUSE),
    [TD_MEDIA] = BASE_TAP(_MEDIA),
    [TD_NUM]   = BASE_TAP(_NUM),
    [TD_SYM]   = BASE_TAP(_SYM),
    [TD_FUN]   = BASE_TAP(_FUN),
    [TD_COPY]  = SHORTCUT_TAP(LCA(KC_Y)),
    [TD_SHOT]  = SHORTCUT_TAP(SCMD(KC_5)),
};

// Which special key (if any) a press types, for the left screen. Tap-hold keys only count when tapped.
static uint8_t special_key(uint16_t keycode, keyrecord_t *record) {
    if (IS_QK_MOD_TAP(keycode)) {
        if (!record->tap.count) return SK_NONE;
        keycode = QK_MOD_TAP_GET_TAP_KEYCODE(keycode);
    } else if (IS_QK_LAYER_TAP(keycode)) {
        if (!record->tap.count) return SK_NONE;
        keycode = QK_LAYER_TAP_GET_TAP_KEYCODE(keycode);
    }
    switch (keycode) {
        case KC_ESC:  return SK_ESC;
        case KC_TAB:  return SK_TAB;
        case KC_SPC:  return SK_SPC;
        case KC_ENT:  return SK_ENT;
        case KC_BSPC: return SK_BSPC;
        case KC_DEL:  return SK_DEL;
        default:      return SK_NONE;
    }
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (record->event.pressed) {
        uint8_t key = special_key(keycode, record);
        if (key != SK_NONE) oled_special_pressed(key);
    }
    return true;
}

// Switches OPT_DH on and off. Runs after every key, so when a quick home-row Opt chord resolves to Opt, the letter
// QMK was holding back behind it already sees the layer.
void post_process_record_user(uint16_t keycode, keyrecord_t *record) {
    uint8_t mods = get_mods();
    bool    on   = get_highest_layer(default_layer_state) == _QWERTY && (mods & MOD_MASK_ALT) && !(mods & MOD_MASK_GUI);
    if (on != layer_state_is(_OPT_DH)) layer_invert(_OPT_DH);
}

// VIA keeps its own copy of the keymap and only replaces it with this file's when the build date changes, so a second
// build flashed the same day would keep running the first build's keymap. This replaces it on every new build instead.
static void reload_keymap_after_new_build(void) {
    // A hash of the build time ("2026-12-04-04:30:11"), to fit the 4 bytes of storage QMK sets aside for the keymap
    uint32_t build = fnv_32a_str((char *)QMK_BUILDDATE, FNV1_32A_INIT);
    if (eeconfig_read_user() != build) {
        dynamic_keymap_reset();
        eeconfig_update_user(build);
    }
}

void keyboard_post_init_user(void) {
    reload_keymap_after_new_build();
    oled_post_init_user();
}

void housekeeping_task_user(void) {
    oled_housekeeping_user();
}

// Which hand each key is on, for Chordal Hold (config.h): a home-row key pressed together with a key on the same
// hand stays a letter. Thumbs and knob clicks ('*') count for either hand, so Cmd + the Tab thumb works one-handed.
const char chordal_hold_layout[MATRIX_ROWS][MATRIX_COLS] PROGMEM = LAYOUT(
    'L', 'L', 'L', 'L', 'L', 'L',                'R', 'R', 'R', 'R', 'R', 'R',
    'L', 'L', 'L', 'L', 'L', 'L',                'R', 'R', 'R', 'R', 'R', 'R',
    'L', 'L', 'L', 'L', 'L', 'L',                'R', 'R', 'R', 'R', 'R', 'R',
    'L', 'L', 'L', 'L', 'L', 'L', '*',      '*', 'R', 'R', 'R', 'R', 'R', 'R',
              '*', '*', '*', '*', '*',      '*', '*', '*', '*', '*'
);

#if defined(ENCODER_MAP_ENABLE)
// Left knob: volume. Right knob: scroll like a mouse wheel; hold NAV to make it
// prev/next track instead. (One entry per layer required.)
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [_QWERTY]  = { ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(MS_WHLU, MS_WHLD) },
    [_COLEMAK] = { ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(MS_WHLU, MS_WHLD) },
    [_TAP]     = { ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(MS_WHLU, MS_WHLD) },
    [_OPT_DH]  = { ENCODER_CCW_CW(_______, _______), ENCODER_CCW_CW(_______, _______) },
    [_SYM]     = { ENCODER_CCW_CW(_______, _______), ENCODER_CCW_CW(_______, _______) },
    [_NUM]     = { ENCODER_CCW_CW(_______, _______), ENCODER_CCW_CW(_______, _______) },
    [_NAV]     = { ENCODER_CCW_CW(_______, _______), ENCODER_CCW_CW(KC_MRWD, KC_MFFD) },
    [_FUN]     = { ENCODER_CCW_CW(_______, _______), ENCODER_CCW_CW(_______, _______) },
    [_MEDIA]   = { ENCODER_CCW_CW(RM_VALD, RM_VALU), ENCODER_CCW_CW(RM_SPDD, RM_SPDU) },
    [_MOUSE]   = { ENCODER_CCW_CW(_______, _______), ENCODER_CCW_CW(_______, _______) },
    [_BUTTON]  = { ENCODER_CCW_CW(_______, _______), ENCODER_CCW_CW(_______, _______) },
};
#endif
