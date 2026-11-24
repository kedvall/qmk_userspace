// Copyright 2026 Kanyon
// SPDX-License-Identifier: GPL-2.0-or-later
//
// Starting point: the Sofle Choc build-guide default layout (macOS flavour),
// plus a Colemak-DH base layer. Red layer = NAV (left thumb), blue layer = SYM
// (right thumb), hold both = ADJUST.
#include QMK_KEYBOARD_H

enum layers {
    _QWERTY,
    _COLEMAK,
    _CORNE,  // optional overlay on either base: Corne-size practice (toggle on ADJUST)
    _OPT_DH, // QWERTY only, while Opt is held: H J K L send M N E I (see post_process_record_user)
    _NAV,    // red
    _SYM,    // blue
    _ADJUST, // NAV + SYM held together
};

enum custom_keycodes {
    OLED_NXT = QK_USER, // switch the right screen between cheat sheet and Bongo Cat
    CORNE,              // Corne mode on/off (saved, so it survives unplugging)
};

#include "oled.c" // screens; uses the layer names above

// Tap for Enter, hold for NAV. Space has its own key so it's never held back waiting to see if it's a layer.
#define NAV_ENT LT(_NAV, KC_ENT)
#define SYM     MO(_SYM)
#define QWERTY  PDF(_QWERTY)   // persistent default layer (saved to EEPROM)
#define COLEMAK PDF(_COLEMAK)

#define HERDR   C(KC_B)       // herdr prefix (Ctrl-B)

// VoiceInk's shortcut, in toggle mode: tap to start dictating, tap again to stop. Plain F18 does things in JetBrains
// IDEs, so it's sent with all four modifiers held, a combination nothing else binds.
#define VOICE   HYPR(KC_F18)
#define ESC_CTL MT(MOD_LCTL, KC_ESC)
// JetBrains Previous/Next Change, bound in the IDE keymap. Plain F7 is also Step Into while debugging.
#define CHG_PRV HYPR(KC_F6)
#define CHG_NXT HYPR(KC_F7)
// Hold for Opt so AeroSpace's Opt+left-hand bindings stay one per hand. A mod-tap can only tap a plain key, so the
// F18 here is a placeholder: process_record_user sends VOICE instead.
#define VOI_OPT MT(MOD_RALT, KC_F18)

// Shift+Backspace = forward Delete, like Fn+Backspace on a Mac keyboard. Keeps NAV+Backspace free for Tab.
const key_override_t shift_bspc_del = ko_make_basic(MOD_MASK_SHIFT, KC_BSPC, KC_DEL);
const key_override_t *key_overrides[] = { &shift_bspc_del };

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
/*
 * QWERTY
 * ,-----------------------------------------.                    ,-----------------------------------------.
 * |  `   |   1  |   2  |   3  |   4  |   5  |                    |   6  |   7  |   8  |   9  |   0  |  `   |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * | ESC  |   Q  |   W  |   E  |   R  |   T  |                    |   Y  |   U  |   I  |   O  |   P  | Bspc |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * | Tab  |   A  |   S  |   D  |   F  |   G  |-------.    ,-------|   H  |   J  |   K  |   L  |   ;  |  '   |
 * |------+------+------+------+------+------| Mute  |    | Play  |------+------+------+------+------+------|
 * |LShift|   Z  |   X  |   C  |   V  |   B  |-------|    |-------|   N  |   M  |   ,  |   .  |   /  |RShift|
 * `-----------------------------------------/       /     \      \-----------------------------------------'
 *            | Ctrl | Opt  | Cmd  |NAV/Ent| /Enter /       \ SYM  \  |Space | Cmd  | Opt  | Ctrl |
 *            `----------------------------------'           '------''---------------------------'
 */
[_QWERTY] = LAYOUT(
    KC_GRV,  KC_1,    KC_2,    KC_3,    KC_4,    KC_5,                        KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_GRV,
    KC_ESC,  KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,                        KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,    KC_BSPC,
    KC_TAB,  KC_A,    KC_S,    KC_D,    KC_F,    KC_G,                        KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN, KC_QUOT,
    KC_LSFT, KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,    KC_MUTE,   KC_MPLY, KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH, KC_RSFT,
                      KC_LCTL, KC_LOPT, KC_LCMD, NAV_ENT, KC_ENT,    SYM,     KC_SPC,  KC_RCMD, KC_ROPT, KC_RCTL
),
/*
 * COLEMAK (the DH variant: D and H move off the inner column to the bottom row, so the index fingers curl down
 * instead of stretching sideways)
 * ,-----------------------------------------.                    ,-----------------------------------------.
 * |  `   |   1  |   2  |   3  |   4  |   5  |                    |   6  |   7  |   8  |   9  |   0  |  `   |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * | ESC  |   Q  |   W  |   F  |   P  |   B  |                    |   J  |   L  |   U  |   Y  |   ;  | Bspc |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * | Tab  |   A  |   R  |   S  |   T  |   G  |-------.    ,-------|   M  |   N  |   E  |   I  |   O  |  '   |
 * |------+------+------+------+------+------| Mute  |    | Play  |------+------+------+------+------+------|
 * |LShift|   Z  |   X  |   C  |   D  |   V  |-------|    |-------|   K  |   H  |   ,  |   .  |   /  |RShift|
 * `-----------------------------------------/       /     \      \-----------------------------------------'
 *            | Ctrl | Opt  | Cmd  |NAV/Ent| /Enter /       \ SYM  \  |Space | Cmd  | Opt  | Ctrl |
 *            `----------------------------------'           '------''---------------------------'
 */
[_COLEMAK] = LAYOUT(
    KC_GRV,  KC_1,    KC_2,    KC_3,    KC_4,    KC_5,                        KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_GRV,
    KC_ESC,  KC_Q,    KC_W,    KC_F,    KC_P,    KC_B,                        KC_J,    KC_L,    KC_U,    KC_Y,    KC_SCLN, KC_BSPC,
    KC_TAB,  KC_A,    KC_R,    KC_S,    KC_T,    KC_G,                        KC_M,    KC_N,    KC_E,    KC_I,    KC_O,    KC_QUOT,
    KC_LSFT, KC_Z,    KC_X,    KC_C,    KC_D,    KC_V,    KC_MUTE,   KC_MPLY, KC_K,    KC_H,    KC_COMM, KC_DOT,  KC_SLSH, KC_RSFT,
                      KC_LCTL, KC_LOPT, KC_LCMD, NAV_ENT, KC_ENT,    SYM,     KC_SPC,  KC_RCMD, KC_ROPT, KC_RCTL
),
/*
 * CORNE mode - laid over QWERTY/Colemak to practise on a Corne-size board (3 rows x 6 columns + 3 thumbs per side).
 * Letters come from the base layer underneath; the number row and two outer thumb keys per side are off.
 * Numbers/backtick are on SYM. Knobs still work. Esc/Ct: tap Esc, hold Ctrl. Voi/Op: tap VoiceInk, hold Opt.
 * Tab is NAV + Space; the top-left key is off so the pinky stops reaching for it.
 * ,-----------------------------------------.                    ,-----------------------------------------.
 * |  --  |  --  |  --  |  --  |  --  |  --  |                    |  --  |  --  |  --  |  --  |  --  |  --  |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |  --  |      |      |      |      |      |                    |      |      |      |      |      | Bspc |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |Esc/Ct|      |      |      |      |      |-------.    ,-------|      |      |      |      |      |  '   |
 * |------+------+------+------+------+------|       |    |       |------+------+------+------+------+------|
 * |Shift |      |      |      |      |      |-------|    |-------|      |      |      |      |      |Shift |
 * `-----------------------------------------/       /     \      \-----------------------------------------'
 *            |  --  |  --  | Cmd  |NAV/Ent| / Opt  /       \ SYM  \  |Space |Voi/Op|  --  |  --  |
 *            `----------------------------------'           '------''---------------------------'
 */
[_CORNE] = LAYOUT(
    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,                     XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
    XXXXXXX, _______, _______, _______, _______, _______,                     _______, _______, _______, _______, _______, KC_BSPC,
    ESC_CTL, _______, _______, _______, _______, _______,                     _______, _______, _______, _______, _______, _______,
    _______, _______, _______, _______, _______, _______, _______,   _______, _______, _______, _______, _______, _______, _______,
                      XXXXXXX, XXXXXXX, KC_LCMD, _______, KC_LOPT,   _______, _______, VOI_OPT, XXXXXXX, XXXXXXX
),
/*
 * OPT_DH - on the QWERTY base, holding Opt (without Cmd) turns the H J K L keys into M N E I. AeroSpace and herdr
 * move with Opt + M N E I, which sit on those keys in Colemak-DH, so the moves stay in one place on both layouts.
 * Every other letter is left alone: workspaces are picked by letter name, not position. Remove once QWERTY is gone.
 */
[_OPT_DH] = LAYOUT(
    _______, _______, _______, _______, _______, _______,                     _______, _______, _______, _______, _______, _______,
    _______, _______, _______, _______, _______, _______,                     _______, _______, _______, _______, _______, _______,
    _______, _______, _______, _______, _______, _______,                     KC_M,    KC_N,    KC_E,    KC_I,    _______, _______,
    _______, _______, _______, _______, _______, _______, _______,   _______, _______, _______, _______, _______, _______, _______,
                      _______, _______, _______, _______, _______,   _______, _______, _______, _______, _______
),
/*
 * NAV (red) - hold left thumb. F-keys sit over SYM's numbers (F5 = NAV + the key that's 5 on SYM).
 * CapsWd: capitals until the next space/punctuation; - types _ meanwhile. Shift+CapsWd = Caps Lock.
 * Tab is on the Space thumb, so Cmd+Tab = NAV + the Cmd here + Space (Opt+Tab for AeroSpace likewise).
 * SYM's thumb is left through so NAV + SYM still reaches ADJUST.
 * ,-----------------------------------------.                    ,-----------------------------------------.
 * |      |      |      |      |      |      |                    |      |      |      |      |      |      |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * | F11  |  F1  |  F2  |  F3  |  F4  |  F5  |                    |  F6  |  F7  |  F8  |  F9  | F10  | F12  |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |      | Opt  | Ctrl |Shift | Cmd  |CapsWd|-------.    ,-------| Left | Down |  Up  | Right|      |      |
 * |------+------+------+------+------+------|       |    |       |------+------+------+------+------+------|
 * |Shift |      |      |ChgPrv|ChgNxt| ^B   |-------|    |-------|      | PgDn | PgUp |      |      | Shift|
 * `-----------------------------------------/       /     \      \-----------------------------------------'
 *            |      |      |      |      | /       /       \      \  | Tab  |      |      |      |
 *            `----------------------------------'           '------''---------------------------'
 */
[_NAV] = LAYOUT(
    _______, _______, _______, _______, _______, _______,                     _______, _______, _______, _______, _______, _______,
    KC_F11,  KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,                       KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_F12,
    _______, KC_LOPT, KC_LCTL, KC_LSFT, KC_LCMD, CW_TOGG,                     KC_LEFT, KC_DOWN, KC_UP,   KC_RGHT, XXXXXXX, XXXXXXX,
    _______, XXXXXXX, XXXXXXX, CHG_PRV, CHG_NXT, HERDR,   _______,   _______, XXXXXXX, KC_PGDN, KC_PGUP, XXXXXXX, XXXXXXX, _______,
                      _______, _______, _______, _______, _______,   _______, KC_TAB,  _______, _______, _______
),
/*
 * SYM (blue) - hold right thumb
 * ,-----------------------------------------.                    ,-----------------------------------------.
 * | F12  |  F1  |  F2  |  F3  |  F4  |  F5  |                    |  F6  |  F7  |  F8  |  F9  | F10  | F11  |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |  `   |   1  |   2  |   3  |   4  |   5  |                    |   6  |   7  |   8  |   9  |   0  | Bspc |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * | Tab  |   !  |   @  |   #  |   $  |   %  |-------.    ,-------|   ^  |   &  |   *  |   (  |   )  |   |  |
 * |------+------+------+------+------+------|       |    |       |------+------+------+------+------+------|
 * | Shift|  =   |  ~   |  +   |   {  |   }  |-------|    |-------|   [  |   ]  |   _  |   -  |   \  | Shift|
 * `-----------------------------------------/       /     \      \-----------------------------------------'
 *            |      |      |      |      | /       /       \      \  |      |      |      |      |
 *            `----------------------------------'           '------''---------------------------'
 */
[_SYM] = LAYOUT(
    KC_F12,  KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,                       KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_F11,
    KC_GRV,  KC_1,    KC_2,    KC_3,    KC_4,    KC_5,                        KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    _______,
    _______, KC_EXLM, KC_AT,   KC_HASH, KC_DLR,  KC_PERC,                     KC_CIRC, KC_AMPR, KC_ASTR, KC_LPRN, KC_RPRN, KC_PIPE,
    _______, KC_EQL,  KC_TILD, KC_PLUS, KC_LCBR, KC_RCBR, _______,   _______, KC_LBRC, KC_RBRC, KC_UNDS, KC_MINS, KC_BSLS, _______,
                      _______, _______, _______, _______, _______,   _______, _______, _______, _______, _______
),
/*
 * ADJUST - hold NAV + SYM
 * ,-----------------------------------------.                    ,-----------------------------------------.
 * |      |      |      |      |      |      |                    |      |      |      |      |      |      |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * | Boot |      |QWERTY|COLMAK| OLED |CORNE |                    |      |      |      |      |      |      |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |RGBTog| Hue+ | Sat+ | Bri+ | Mode+|      |-------.    ,-------|      | Vol- | Mute | Vol+ |      |      |
 * |------+------+------+------+------+------|       |    |       |------+------+------+------+------+------|
 * |      | Hue- | Sat- | Bri- | Mode-|      |-------|    |-------|      | Prev | Play | Next |      |      |
 * `-----------------------------------------/       /     \      \-----------------------------------------'
 *            |      |      |      |      | /       /       \      \  |      |      |      |      |
 *            `----------------------------------'           '------''---------------------------'
 */
[_ADJUST] = LAYOUT(
    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,                     XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
    QK_BOOT, XXXXXXX, QWERTY,  COLEMAK, OLED_NXT,CORNE,                       XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
    RM_TOGG, RM_HUEU, RM_SATU, RM_VALU, RM_NEXT, XXXXXXX,                     XXXXXXX, KC_VOLD, KC_MUTE, KC_VOLU, XXXXXXX, XXXXXXX,
    XXXXXXX, RM_HUED, RM_SATD, RM_VALD, RM_PREV, XXXXXXX, _______,   _______, XXXXXXX, KC_MPRV, KC_MPLY, KC_MNXT, XXXXXXX, XXXXXXX,
                      _______, _______, _______, _______, _______,   _______, _______, _______, _______, _______
),
};

// Which special key (if any) a press types, for the left screen. Tap-hold keys only count when tapped.
static uint8_t special_key(uint16_t keycode, keyrecord_t *record) {
    if (keycode == VOI_OPT) return record->tap.count ? SK_VOICE : SK_NONE;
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
        case KC_ENT:  return SK_ENT;
        case KC_BSPC: return get_mods() & MOD_MASK_SHIFT ? SK_DEL : SK_BSPC; // Shift turns it into Del (key override)
        case KC_DEL:  return SK_DEL;
        default:      return SK_NONE;
    }
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (record->event.pressed) {
        uint8_t key = special_key(keycode, record);
        if (key != SK_NONE) oled_special_pressed(key);
    }
    switch (keycode) {
        case CW_TOGG: // Shift = the alternate function, like Shift+Backspace = Del
            if (!(get_mods() & MOD_MASK_SHIFT)) return true;
            if (record->event.pressed) tap_code(KC_CAPS);
            return false;
        case VOI_OPT:
            if (!record->tap.count) return true; // held: plain Opt
            if (record->event.pressed) tap_code16(VOICE);
            return false;
        case OLED_NXT:
            if (record->event.pressed) oled_next_mode();
            return false; // handled, nothing to send to the computer
        case CORNE:
            if (record->event.pressed) {
                layer_invert(_CORNE);
                user_config.corne = layer_state_is(_CORNE);
                eeconfig_update_user(user_config.raw);
            }
            return false;
    }
    return true;
}

// Switches OPT_DH on and off. Runs after every key, so when a quick Voice/Opt chord resolves to Opt, the letter QMK
// was holding back behind it already sees the layer.
void post_process_record_user(uint16_t keycode, keyrecord_t *record) {
    uint8_t mods = get_mods();
    bool    on   = get_highest_layer(default_layer_state) == _QWERTY && (mods & MOD_MASK_ALT) && !(mods & MOD_MASK_GUI);
    if (on != layer_state_is(_OPT_DH)) layer_invert(_OPT_DH);
}

void keyboard_post_init_user(void) {
    oled_post_init_user(); // also loads user_config from EEPROM
    if (user_config.corne) layer_on(_CORNE);
}

void housekeeping_task_user(void) {
    oled_housekeeping_user();
}

// With Opt already held, Esc/Ctrl is always Ctrl as soon as another key goes down (Ctrl+Opt chords for herdr).
// Esc never makes sense in that chord, and normally Ctrl only wins once that other key is released.
bool get_hold_on_other_key_press(uint16_t keycode, keyrecord_t *record) {
    return keycode == ESC_CTL && (get_mods() & MOD_MASK_ALT);
}

// Holding both NAV and SYM turns on ADJUST.
layer_state_t layer_state_set_user(layer_state_t state) {
    return update_tri_layer_state(state, _NAV, _SYM, _ADJUST);
}

#if defined(ENCODER_MAP_ENABLE)
// Left knob: volume. Right knob: scroll like a mouse wheel; hold NAV to make it
// prev/next track instead. (One entry per layer required.)
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [_QWERTY]  = { ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(MS_WHLU, MS_WHLD) },
    [_COLEMAK] = { ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(MS_WHLU, MS_WHLD) },
    [_CORNE]   = { ENCODER_CCW_CW(_______, _______), ENCODER_CCW_CW(_______, _______) },
    [_OPT_DH]  = { ENCODER_CCW_CW(_______, _______), ENCODER_CCW_CW(_______, _______) },
    [_NAV]     = { ENCODER_CCW_CW(_______, _______), ENCODER_CCW_CW(KC_MPRV, KC_MNXT) },
    [_SYM]     = { ENCODER_CCW_CW(_______, _______), ENCODER_CCW_CW(_______, _______) },
    [_ADJUST]  = { ENCODER_CCW_CW(RM_VALD, RM_VALU), ENCODER_CCW_CW(RM_SPDD, RM_SPDU) },
};
#endif
