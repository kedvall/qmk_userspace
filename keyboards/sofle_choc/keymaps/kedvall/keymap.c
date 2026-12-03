// Copyright 2026 Kanyon
// SPDX-License-Identifier: GPL-2.0-or-later
//
// Starting point: the Sofle Choc build-guide default layout (macOS flavour),
// plus a Colemak-DH base layer. The right thumb moves, the left thumbs type: red layer = NAV (right inner thumb),
// blue layer = SYM (left middle thumb), NUM = numpad (left inner thumb), hold NUM + NAV = ADJUST.
//
// One place for everything: Ctrl/Opt/Cmd are on the home row (hold the key), Shift is the outer pinky key, and the
// thumbs only hold layers or type Tab/Enter/Space/Voice. Hold a modifier on the hand opposite the key it goes with.
#include QMK_KEYBOARD_H

enum layers {
    _QWERTY,
    _COLEMAK,
    _MIRYOKU, // Colemak-DH with Miryoku's thumbs and NUM/SYM
    _OPT_DH,  // QWERTY only, while Opt is held: letters send Colemak-DH (see post_process_record_user)
    _NAV,     // red
    _SYM,     // blue
    _NUM,
    _MSYM,    // Miryoku's SYM and NUM, on the left hand
    _MNUM,
    _ADJUST,  // NUM + NAV held together (Esc thumb on MIRYOKU)
};

// Layer keys are plain holds: no tap action, so nothing waits to see whether they were tapped.
#define NAV     MO(_NAV)
#define SYM     MO(_SYM)
#define NUM     MO(_NUM)

// MIRYOKU's thumbs tap for a key and hold for a layer. Flow Tap (config.h) makes Space a plain Space mid-typing,
// so it doesn't wait for the key to come up. Enter and Bspc don't get that: a symbol or digit right after a letter
// still needs the hold.
#define ESC_ADJ LT(_ADJUST, KC_ESC)
#define SPC_NAV LT(_NAV, KC_SPC)
#define ENT_SYM LT(_MSYM, KC_ENT)
#define BSP_NUM LT(_MNUM, KC_BSPC)

// Home-row mods: tap for the letter, hold for the modifier. Mirrored on both hands: pinky Ctrl, ring Opt, middle
// Cmd. Index fingers stay plain letters, since they type too often to risk misfires. QWERTY first, then Colemak-DH.
#define CTL_A   LCTL_T(KC_A)
#define OPT_S   LOPT_T(KC_S)
#define CMD_D   LCMD_T(KC_D)
#define CMD_K   RCMD_T(KC_K)
#define OPT_L   ROPT_T(KC_L)
#define CTL_SCN RCTL_T(KC_SCLN)
#define OPT_R   LOPT_T(KC_R)
#define CMD_S   LCMD_T(KC_S)
#define CMD_E   RCMD_T(KC_E)
#define OPT_I   ROPT_T(KC_I)
#define CTL_O   RCTL_T(KC_O)

#define QWERTY  PDF(_QWERTY)   // persistent default layer (saved to EEPROM)
#define COLEMAK PDF(_COLEMAK)
#define MIRYOKU PDF(_MIRYOKU)

#define HERDR   C(KC_B)       // herdr prefix (Ctrl-B)

// VoiceInk's shortcut, in toggle mode: tap to start dictating, tap again to stop. Plain F18 does things in JetBrains
// IDEs, so it's sent with all four modifiers held, a combination nothing else binds.
#define VOICE   HYPR(KC_F18)
// JetBrains Previous/Next Change, bound in the IDE keymap. Plain F7 is also Step Into while debugging.
#define CHG_PRV HYPR(KC_F6)
#define CHG_NXT HYPR(KC_F7)

#include "oled.c" // screens; uses the layer and key names above

// Q is a reach for the left pinky, so W + the key right of it (QWERTY E, Colemak F) pressed together also types it.
// COMBO_ONLY_FROM_LAYER in config.h makes combos go by position, so this is the same two keys on both layouts.
const uint16_t PROGMEM q_combo[] = {KC_W, KC_E, COMBO_END};
combo_t key_combos[] = { COMBO(q_combo, KC_Q) };

// Only on the letter layers: on NAV the same two keys are F2 + F3.
bool combo_should_trigger(uint16_t combo_index, combo_t *combo, uint16_t keycode, keyrecord_t *record) {
    return get_highest_layer(layer_state) < _NAV;
}

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
/*
 * QWERTY. Ctl/Opt/Cmd under a letter = hold that letter for the modifier.
 * ,-----------------------------------------.                    ,-----------------------------------------.
 * |  `   |   1  |   2  |   3  |   4  |   5  |                    |   6  |   7  |   8  |   9  |   0  |  `   |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |Voice |   Q  |   W  |   E  |   R  |   T  |                    |   Y  |   U  |   I  |   O  |   P  | Bspc |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * | Esc  | A Ctl| S Opt| D Cmd|   F  |   G  |-------.    ,-------|   H  |   J  | K Cmd| L Opt| ; Ctl|  '   |
 * |------+------+------+------+------+------| Mute  |    | Play  |------+------+------+------+------+------|
 * |Shift |   Z  |   X  |   C  |   V  |   B  |-------|    |-------|   N  |   M  |   ,  |   .  |   /  |Shift |
 * `-----------------------------------------/       /     \      \-----------------------------------------'
 *            |      |      | Tab  | SYM  | / NUM  /       \ NAV  \  |Space |Enter |      |      |
 *            `----------------------------------'           '------''---------------------------'
 */
[_QWERTY] = LAYOUT(
    KC_GRV,  KC_1,    KC_2,    KC_3,    KC_4,    KC_5,                        KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_GRV,
    VOICE,   KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,                        KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,    KC_BSPC,
    KC_ESC,  CTL_A,   OPT_S,   CMD_D,   KC_F,    KC_G,                        KC_H,    KC_J,    CMD_K,   OPT_L,   CTL_SCN, KC_QUOT,
    KC_LSFT, KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,    KC_MUTE,   KC_MPLY, KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH, KC_RSFT,
                      XXXXXXX, XXXXXXX, KC_TAB,  SYM,     NUM,       NAV,     KC_SPC,  KC_ENT,  XXXXXXX, XXXXXXX
),
/*
 * COLEMAK (the DH variant: D and H move off the inner column to the bottom row, so the index fingers curl down
 * instead of stretching sideways)
 * ,-----------------------------------------.                    ,-----------------------------------------.
 * |  `   |   1  |   2  |   3  |   4  |   5  |                    |   6  |   7  |   8  |   9  |   0  |  `   |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |Voice |   Q  |   W  |   F  |   P  |   B  |                    |   J  |   L  |   U  |   Y  |   ;  | Bspc |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * | Esc  | A Ctl| R Opt| S Cmd|   T  |   G  |-------.    ,-------|   M  |   N  | E Cmd| I Opt| O Ctl|  '   |
 * |------+------+------+------+------+------| Mute  |    | Play  |------+------+------+------+------+------|
 * |Shift |   Z  |   X  |   C  |   D  |   V  |-------|    |-------|   K  |   H  |   ,  |   .  |   /  |Shift |
 * `-----------------------------------------/       /     \      \-----------------------------------------'
 *            |      |      | Tab  | SYM  | / NUM  /       \ NAV  \  |Space |Enter |      |      |
 *            `----------------------------------'           '------''---------------------------'
 */
[_COLEMAK] = LAYOUT(
    KC_GRV,  KC_1,    KC_2,    KC_3,    KC_4,    KC_5,                        KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_GRV,
    VOICE,   KC_Q,    KC_W,    KC_F,    KC_P,    KC_B,                        KC_J,    KC_L,    KC_U,    KC_Y,    KC_SCLN, KC_BSPC,
    KC_ESC,  CTL_A,   OPT_R,   CMD_S,   KC_T,    KC_G,                        KC_M,    KC_N,    CMD_E,   OPT_I,   CTL_O,   KC_QUOT,
    KC_LSFT, KC_Z,    KC_X,    KC_C,    KC_D,    KC_V,    KC_MUTE,   KC_MPLY, KC_K,    KC_H,    KC_COMM, KC_DOT,  KC_SLSH, KC_RSFT,
                      XXXXXXX, XXXXXXX, KC_TAB,  SYM,     NUM,       NAV,     KC_SPC,  KC_ENT,  XXXXXXX, XXXXXXX
),
/*
 * MIRYOKU - Colemak-DH with Miryoku's thumbs (https://github.com/manna-harbour/miryoku): tap for the key, hold for
 * the layer. ' takes ;'s place, as in Miryoku; ; and : are on NUM and SYM. The outer columns stay as on COLEMAK.
 * ,-----------------------------------------.                    ,-----------------------------------------.
 * |  `   |   1  |   2  |   3  |   4  |   5  |                    |   6  |   7  |   8  |   9  |   0  |  `   |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |Voice |   Q  |   W  |   F  |   P  |   B  |                    |   J  |   L  |   U  |   Y  |   '  | Bspc |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * | Esc  | A Ctl| R Opt| S Cmd|   T  |   G  |-------.    ,-------|   M  |   N  | E Cmd| I Opt| O Ctl|  '   |
 * |------+------+------+------+------+------| Mute  |    | Play  |------+------+------+------+------+------|
 * |Shift |   Z  |   X  |   C  |   D  |   V  |-------|    |-------|   K  |   H  |   ,  |   .  |   /  |Shift |
 * `-----------------------------------------/       /     \      \-----------------------------------------'
 *            |      |      | Esc  |Space | / Tab  /       \Enter \  | Bspc | Del  |      |      |
 *            |      |      |ADJUST| NAV  |/      /         \ SYM  \ | NUM  |      |      |      |
 *            `----------------------------------'           '------''---------------------------'
 */
[_MIRYOKU] = LAYOUT(
    KC_GRV,  KC_1,    KC_2,    KC_3,    KC_4,    KC_5,                        KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_GRV,
    VOICE,   KC_Q,    KC_W,    KC_F,    KC_P,    KC_B,                        KC_J,    KC_L,    KC_U,    KC_Y,    KC_QUOT, KC_BSPC,
    KC_ESC,  CTL_A,   OPT_R,   CMD_S,   KC_T,    KC_G,                        KC_M,    KC_N,    CMD_E,   OPT_I,   CTL_O,   KC_QUOT,
    KC_LSFT, KC_Z,    KC_X,    KC_C,    KC_D,    KC_V,    KC_MUTE,   KC_MPLY, KC_K,    KC_H,    KC_COMM, KC_DOT,  KC_SLSH, KC_RSFT,
                      XXXXXXX, XXXXXXX, ESC_ADJ, SPC_NAV, KC_TAB,    ENT_SYM, BSP_NUM, KC_DEL,  XXXXXXX, XXXXXXX
),
/*
 * OPT_DH - on the QWERTY base, holding Opt (without Cmd) turns the letters into Colemak-DH. AeroSpace and herdr
 * bindings are Opt + a key position (focus on N E I O, workspaces on the left hand), and this keeps every position
 * sending the same letter on both layouts. Remove once QWERTY is gone.
 */
[_OPT_DH] = LAYOUT(
    _______, _______, _______, _______, _______, _______,                     _______, _______, _______, _______, _______, _______,
    _______, _______, _______, KC_F,    KC_P,    KC_B,                        KC_J,    KC_L,    KC_U,    KC_Y,    KC_SCLN, _______,
    _______, _______, OPT_R,   CMD_S,   KC_T,    _______,                     KC_M,    KC_N,    CMD_E,   OPT_I,   CTL_O,   _______,
    _______, _______, _______, _______, KC_D,    KC_V,    _______,   _______, KC_K,    KC_H,    _______, _______, _______, _______,
                      _______, _______, _______, _______, _______,   _______, _______, _______, _______, _______
),
/*
 * NAV (red) - hold right inner thumb (the Space thumb on MIRYOKU): arrows on the right hand's four home keys (Miryoku's
 * placement: no reach to the inner column). The left home row is plain Ctl/Opt/Cmd/Shift here, the first three in
 * the same places as on the letters, so Opt+arrow (word), Cmd+arrow (line) and Shift+arrow (select) are quick.
 * CapsWd: capitals until the next space/punctuation; - types _ meanwhile.
 * F1-F10 run across the two halves, F11 and F12 sit at either end. Del is NAV + ' (the only Del off MIRYOKU).
 * ,-----------------------------------------.                    ,-----------------------------------------.
 * |      |      |      |      |      |      |                    |      |      |      |      |      |      |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * | F11  |  F1  |  F2  |  F3  |  F4  |  F5  |                    |  F6  |  F7  |  F8  |  F9  | F10  | F12  |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |      | Ctrl | Opt  | Cmd  | Shift|CapsWd|-------.    ,-------|      | Left | Down |  Up  | Right| Del  |
 * |------+------+------+------+------+------|       |    |       |------+------+------+------+------+------|
 * |Shift |      |      |ChgPrv|ChgNxt|      |-------|    |-------|      | Home | PgDn | PgUp | End  | Shift|
 * `-----------------------------------------/       /     \      \-----------------------------------------'
 *            |      |      |      |      | /       /       \ held \  |      |      |      |      |
 *            `----------------------------------'           '------''---------------------------'
 */
[_NAV] = LAYOUT(
    _______, _______, _______, _______, _______, _______,                     _______, _______, _______, _______, _______, _______,
    KC_F11,  KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,                       KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_F12,
    _______, KC_LCTL, KC_LOPT, KC_LCMD, KC_LSFT, CW_TOGG,                    XXXXXXX, KC_LEFT, KC_DOWN, KC_UP,   KC_RGHT, KC_DEL,
    _______, XXXXXXX, XXXXXXX, CHG_PRV, CHG_NXT, XXXXXXX, _______,   _______, XXXXXXX, KC_HOME, KC_PGDN, KC_PGUP, KC_END,  _______,
                      _______, _______, _______, _______, _______,   _______, _______, _______, _______, _______
),
/*
 * SYM (blue) - hold left middle thumb. The home row is the shifted number row, in order. Brackets and - _ = + sit
 * on the right hand (the other hand from the thumb). The right inner column stays empty: it's a stretch, and the herdr
 * split (-) is used a lot. On the left, | ~ ` go on the strongest fingers by how often they're used, \ mirrors the
 * base layer's /, and ^B (herdr prefix) is on Colemak's B.
 * ,-----------------------------------------.                    ,-----------------------------------------.
 * | F11  |  F1  |  F2  |  F3  |  F4  |  F5  |                    |  F6  |  F7  |  F8  |  F9  | F10  | F12  |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |      |      |   `  |   ~  |   |  |  ^B  |                    |      |   [  |   ]  |   {  |   }  | Bspc |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |      |   !  |   @  |   #  |   $  |   %  |-------.    ,-------|   ^  |   &  |   *  |   (  |   )  |      |
 * |------+------+------+------+------+------|       |    |       |------+------+------+------+------+------|
 * | Shift|   \  |      |      |      |      |-------|    |-------|      |   -  |   _  |   =  |   +  | Shift|
 * `-----------------------------------------/       /     \      \-----------------------------------------'
 *            |      |      |      | held | /       /       \      \  |      |      |      |      |
 *            `----------------------------------'           '------''---------------------------'
 */
[_SYM] = LAYOUT(
    KC_F11,  KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,                       KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_F12,
    _______, XXXXXXX, KC_GRV,  KC_TILD, KC_PIPE, HERDR,                       XXXXXXX, KC_LBRC, KC_RBRC, KC_LCBR, KC_RCBR, _______,
    _______, KC_EXLM, KC_AT,   KC_HASH, KC_DLR,  KC_PERC,                     KC_CIRC, KC_AMPR, KC_ASTR, KC_LPRN, KC_RPRN, XXXXXXX,
    _______, KC_BSLS, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, _______,   _______, XXXXXXX, KC_MINS, KC_UNDS, KC_EQL,  KC_PLUS, _______,
                      _______, _______, _______, _______, _______,   _______, _______, _______, _______, _______
),
/*
 * NUM - hold left inner thumb; a numpad for the right hand, with 0 and . on the Space and Enter thumbs (IP addresses
 * stay on one hand). NAV's thumb is left through so NUM + NAV reaches ADJUST. The left home row is plain
 * Ctl/Opt/Cmd/Shift, as on NAV.
 * ,-----------------------------------------.                    ,-----------------------------------------.
 * |      |      |      |      |      |      |                    |      |      |      |      |      |      |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |      |      |      |      |      |      |                    |   /  |   7  |   8  |   9  |   -  | Bspc |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |      | Ctrl | Opt  | Cmd  | Shift|      |-------.    ,-------|   *  |   4  |   5  |   6  |   +  |      |
 * |------+------+------+------+------+------|       |    |       |------+------+------+------+------+------|
 * |Shift |      |      |      |      |      |-------|    |-------|   ,  |   1  |   2  |   3  |   =  | Shift|
 * `-----------------------------------------/       /     \      \-----------------------------------------'
 *            |      |      |      |      | / held /       \      \  |  0   |  .   |      |      |
 *            `----------------------------------'           '------''---------------------------'
 */
[_NUM] = LAYOUT(
    _______, _______, _______, _______, _______, _______,                     _______, _______, _______, _______, _______, _______,
    _______, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,                     KC_SLSH, KC_7,    KC_8,    KC_9,    KC_MINS, _______,
    _______, KC_LCTL, KC_LOPT, KC_LCMD, KC_LSFT, XXXXXXX,                     KC_ASTR, KC_4,    KC_5,    KC_6,    KC_PLUS, XXXXXXX,
    _______, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, _______,   _______, KC_COMM, KC_1,    KC_2,    KC_3,    KC_EQL,  _______,
                      _______, _______, _______, _______, _______,   _______, KC_0,    KC_DOT,  _______, _______
),
/*
 * MIRYOKU's SYM - hold right inner thumb (Enter). Every key is the one in the same place on MNUM with Shift held,
 * except the ( ) thumbs. The right home row is plain Shift/Cmd/Opt/Ctrl. Ctrl-B (herdr) is O held + B.
 * ,-----------------------------------------.                    ,-----------------------------------------.
 * |      |      |      |      |      |      |                    |      |      |      |      |      |      |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |      |   {  |   &  |   *  |   (  |   }  |                    |      |      |      |      |      |      |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |      |   :  |   $  |   %  |   ^  |   +  |-------.    ,-------|      | Shift| Cmd  | Opt  | Ctrl |      |
 * |------+------+------+------+------+------|       |    |       |------+------+------+------+------+------|
 * |      |   ~  |   !  |   @  |   #  |   |  |-------|    |-------|      |      |      |      |      |      |
 * `-----------------------------------------/       /     \      \-----------------------------------------'
 *            |      |      |   (  |   )  | /  _   /       \ held \  |      |      |      |      |
 *            `----------------------------------'           '------''---------------------------'
 */
[_MSYM] = LAYOUT(
    _______, _______, _______, _______, _______, _______,                     _______, _______, _______, _______, _______, _______,
    _______, KC_LCBR, KC_AMPR, KC_ASTR, KC_LPRN, KC_RCBR,                     XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, _______,
    _______, KC_COLN, KC_DLR,  KC_PERC, KC_CIRC, KC_PLUS,                     XXXXXXX, KC_RSFT, KC_RCMD, KC_ROPT, KC_RCTL, XXXXXXX,
    _______, KC_TILD, KC_EXLM, KC_AT,   KC_HASH, KC_PIPE, _______,   _______, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, _______,
                      _______, _______, KC_LPRN, KC_RPRN, KC_UNDS,   _______, _______, _______, _______, _______
),
/*
 * MIRYOKU's NUM - hold right middle thumb (Bspc). A numpad for the left hand, 0 on the Space thumb; the right home
 * row is plain Shift/Cmd/Opt/Ctrl.
 * ,-----------------------------------------.                    ,-----------------------------------------.
 * |      |      |      |      |      |      |                    |      |      |      |      |      |      |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |      |   [  |   7  |   8  |   9  |   ]  |                    |      |      |      |      |      |      |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |      |   ;  |   4  |   5  |   6  |   =  |-------.    ,-------|      | Shift| Cmd  | Opt  | Ctrl |      |
 * |------+------+------+------+------+------|       |    |       |------+------+------+------+------+------|
 * |      |   `  |   1  |   2  |   3  |   \  |-------|    |-------|      |      |      |      |      |      |
 * `-----------------------------------------/       /     \      \-----------------------------------------'
 *            |      |      |   .  |   0  | /  -   /       \      \  | held |      |      |      |
 *            `----------------------------------'           '------''---------------------------'
 */
[_MNUM] = LAYOUT(
    _______, _______, _______, _______, _______, _______,                     _______, _______, _______, _______, _______, _______,
    _______, KC_LBRC, KC_7,    KC_8,    KC_9,    KC_RBRC,                     XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, _______,
    _______, KC_SCLN, KC_4,    KC_5,    KC_6,    KC_EQL,                      XXXXXXX, KC_RSFT, KC_RCMD, KC_ROPT, KC_RCTL, XXXXXXX,
    _______, KC_GRV,  KC_1,    KC_2,    KC_3,    KC_BSLS, _______,   _______, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, _______,
                      _______, _______, KC_DOT,  KC_0,    KC_MINS,   _______, _______, _______, _______, _______
),
/*
 * ADJUST - hold both inner thumbs (NUM + NAV), or the Esc thumb on MIRYOKU. Laid out like Miryoku's MEDIA layer:
 * the three layouts sit where it has Tap/Extra/Base (its own layout switches), the left home row is plain
 * Ctl/Opt/Cmd/Shift as on NAV and NUM, and Shift + an RGB key runs it backwards. Prev/Next are the macOS media keys:
 * tap to skip, hold to seek (the other kind seeks in Spotify on local files).
 * ,-----------------------------------------.                    ,-----------------------------------------.
 * |      |      |      |      |      |      |                    |      |      |      |      |      |      |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |      | Boot |      |QWERTY|COLMAK|MIRYKU|                    |RGBTog|Effect| Hue+ | Sat+ | Bri+ |      |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |      | Ctrl | Opt  | Cmd  | Shift|      |-------.    ,-------|      | Prev | Vol- | Vol+ | Next |      |
 * |------+------+------+------+------+------|       |    |       |------+------+------+------+------+------|
 * |      |      |      |      |      |      |-------|    |-------|      |      |      |      |      |      |
 * `-----------------------------------------/       /     \      \-----------------------------------------'
 *            |      |      |      |      | /       /       \      \  | Play |      |      |      |
 *            `----------------------------------'           '------''---------------------------'
 */
[_ADJUST] = LAYOUT(
    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,                     XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
    XXXXXXX, QK_BOOT, XXXXXXX, QWERTY,  COLEMAK, MIRYOKU,                     RM_TOGG, RM_NEXT, RM_HUEU, RM_SATU, RM_VALU, XXXXXXX,
    XXXXXXX, KC_LCTL, KC_LOPT, KC_LCMD, KC_LSFT, XXXXXXX,                     XXXXXXX, KC_MRWD, KC_VOLD, KC_VOLU, KC_MFFD, XXXXXXX,
    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, _______,   _______, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
                      _______, _______, _______, _______, _______,   _______, KC_MPLY, _______, _______, _______
),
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

void keyboard_post_init_user(void) {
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

// Holding both inner thumbs (NUM and NAV) turns on ADJUST. Not on MIRYOKU: its Esc thumb holds ADJUST directly, and
// the tri-layer would switch that straight back off.
layer_state_t layer_state_set_user(layer_state_t state) {
    if (get_highest_layer(default_layer_state) == _MIRYOKU) return state;
    return update_tri_layer_state(state, _NUM, _NAV, _ADJUST);
}

#if defined(ENCODER_MAP_ENABLE)
// Left knob: volume. Right knob: scroll like a mouse wheel; hold NAV to make it
// prev/next track instead. (One entry per layer required.)
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [_QWERTY]  = { ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(MS_WHLU, MS_WHLD) },
    [_COLEMAK] = { ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(MS_WHLU, MS_WHLD) },
    [_MIRYOKU] = { ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(MS_WHLU, MS_WHLD) },
    [_OPT_DH]  = { ENCODER_CCW_CW(_______, _______), ENCODER_CCW_CW(_______, _______) },
    [_NAV]     = { ENCODER_CCW_CW(_______, _______), ENCODER_CCW_CW(KC_MRWD, KC_MFFD) },
    [_SYM]     = { ENCODER_CCW_CW(_______, _______), ENCODER_CCW_CW(_______, _______) },
    [_NUM]     = { ENCODER_CCW_CW(_______, _______), ENCODER_CCW_CW(_______, _______) },
    [_MSYM]    = { ENCODER_CCW_CW(_______, _______), ENCODER_CCW_CW(_______, _______) },
    [_MNUM]    = { ENCODER_CCW_CW(_______, _______), ENCODER_CCW_CW(_______, _______) },
    [_ADJUST]  = { ENCODER_CCW_CW(RM_VALD, RM_VALU), ENCODER_CCW_CW(RM_SPDD, RM_SPDU) },
};
#endif
