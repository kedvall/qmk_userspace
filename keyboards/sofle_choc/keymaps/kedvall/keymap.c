// Copyright 2026 Kanyon
// SPDX-License-Identifier: GPL-2.0-or-later
//
// Starting point: the Sofle Choc build-guide default layout (macOS flavour). Both bases, QWERTY and Colemak-DH, use
// Miryoku's thumbs and layers (https://github.com/manna-harbour/miryoku): each thumb taps for a key and holds for a
// layer, and a layer sits on the hand opposite the thumb that holds it.
//
// Ctrl/Opt/Cmd are on the home row (hold the key), Shift is the outer pinky key. Hold a modifier on the hand opposite
// the key it goes with.
#include QMK_KEYBOARD_H

enum layers {
    _QWERTY,
    _COLEMAK,
    _QW_PLN,  // plain index-finger letters, laid over the base while index Shift is off (see update_index_shift)
    _DH_PLN,
    _OPT_DH,  // QWERTY only, while Opt is held: letters send Colemak-DH (see post_process_record_user)
    _NAV,
    _SYM,
    _NUM,
    _MEDIA,
};

// The thumbs, the same on both bases. Flow Tap (config.h) makes Space a plain Space mid-typing, so it doesn't wait
// for the key to come up. Enter and Bspc don't get that: a symbol or digit right after a letter still needs the hold.
#define ESC_MED LT(_MEDIA, KC_ESC)
#define SPC_NAV LT(_NAV, KC_SPC)
#define ENT_SYM LT(_SYM, KC_ENT)
#define BSP_NUM LT(_NUM, KC_BSPC)
// On each layer, the thumb that's holding it. It just falls through; the name labels that key in keymap.svg.
#define MED_HLD _______
#define NAV_HLD _______
#define SYM_HLD _______
#define NUM_HLD _______

// Home-row mods: tap for the letter, hold for the modifier. Mirrored on both hands: pinky Ctrl, ring Opt, middle
// Cmd. Index fingers hold Shift (below), unless that's switched off. QWERTY first, then Colemak-DH.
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
// Shift on the index fingers too, as in Miryoku. On unless switched off from MEDIA; the outer pinky Shifts always work.
#define SHFT_F  LSFT_T(KC_F)
#define SHFT_J  RSFT_T(KC_J)
#define SHFT_T  LSFT_T(KC_T)
#define SHFT_N  RSFT_T(KC_N)

enum custom_keycodes {
    IDX_SFT = QK_USER, // index-finger Shift on/off
};

// NAV's Caps key: tap for Caps Word, double-tap for Caps Lock (see caps_tap)
enum tap_dances { TD_CAPS };
#define CAPS_TD TD(TD_CAPS)

#define QWERTY  PDF(_QWERTY)   // persistent default layer (saved to EEPROM)
#define COLEMAK PDF(_COLEMAK)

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
 * | Esc  | A Ctl| S Opt| D Cmd| F Sft|   G  |-------.    ,-------|   H  | J Sft| K Cmd| L Opt| ; Ctl|  '   |
 * |------+------+------+------+------+------| Mute  |    | Play  |------+------+------+------+------+------|
 * |Shift |   Z  |   X  |   C  |   V  |   B  |-------|    |-------|   N  |   M  |   ,  |   .  |   /  |Shift |
 * `-----------------------------------------/       /     \      \-----------------------------------------'
 *            |      |      | Esc  |Space | / Tab  /       \Enter \  | Bspc | Del  |      |      |
 *            |      |      |MEDIA | NAV  |/      /         \ SYM  \ | NUM  |      |      |      |
 *            `----------------------------------'           '------''---------------------------'
 */
[_QWERTY] = LAYOUT(
    KC_GRV,  KC_1,    KC_2,    KC_3,    KC_4,    KC_5,                        KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_GRV,
    VOICE,   KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,                        KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,    KC_BSPC,
    KC_ESC,  CTL_A,   OPT_S,   CMD_D,   SHFT_F,  KC_G,                        KC_H,    SHFT_J,  CMD_K,   OPT_L,   CTL_SCN, KC_QUOT,
    KC_LSFT, KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,    KC_MUTE,   KC_MPLY, KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH, KC_RSFT,
                      XXXXXXX, XXXXXXX, ESC_MED, SPC_NAV, KC_TAB,    ENT_SYM, BSP_NUM, KC_DEL,  XXXXXXX, XXXXXXX
),
/*
 * COLEMAK - the DH variant: D and H move off the inner column to the bottom row, so the index fingers curl down
 * instead of stretching sideways. ' takes ;'s place, as in Miryoku; ; and : are on NUM and SYM.
 * ,-----------------------------------------.                    ,-----------------------------------------.
 * |  `   |   1  |   2  |   3  |   4  |   5  |                    |   6  |   7  |   8  |   9  |   0  |  `   |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |Voice |   Q  |   W  |   F  |   P  |   B  |                    |   J  |   L  |   U  |   Y  |   '  | Bspc |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * | Esc  | A Ctl| R Opt| S Cmd| T Sft|   G  |-------.    ,-------|   M  | N Sft| E Cmd| I Opt| O Ctl|  '   |
 * |------+------+------+------+------+------| Mute  |    | Play  |------+------+------+------+------+------|
 * |Shift |   Z  |   X  |   C  |   D  |   V  |-------|    |-------|   K  |   H  |   ,  |   .  |   /  |Shift |
 * `-----------------------------------------/       /     \      \-----------------------------------------'
 *            |      |      | Esc  |Space | / Tab  /       \Enter \  | Bspc | Del  |      |      |
 *            |      |      |MEDIA | NAV  |/      /         \ SYM  \ | NUM  |      |      |      |
 *            `----------------------------------'           '------''---------------------------'
 */
[_COLEMAK] = LAYOUT(
    KC_GRV,  KC_1,    KC_2,    KC_3,    KC_4,    KC_5,                        KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_GRV,
    VOICE,   KC_Q,    KC_W,    KC_F,    KC_P,    KC_B,                        KC_J,    KC_L,    KC_U,    KC_Y,    KC_QUOT, KC_BSPC,
    KC_ESC,  CTL_A,   OPT_R,   CMD_S,   SHFT_T,  KC_G,                        KC_M,    SHFT_N,  CMD_E,   OPT_I,   CTL_O,   KC_QUOT,
    KC_LSFT, KC_Z,    KC_X,    KC_C,    KC_D,    KC_V,    KC_MUTE,   KC_MPLY, KC_K,    KC_H,    KC_COMM, KC_DOT,  KC_SLSH, KC_RSFT,
                      XXXXXXX, XXXXXXX, ESC_MED, SPC_NAV, KC_TAB,    ENT_SYM, BSP_NUM, KC_DEL,  XXXXXXX, XXXXXXX
),
/*
 * QW_PLN / DH_PLN - plain index-finger letters (F/J on QWERTY, T/N on Colemak), laid over the matching base while
 * index Shift is switched off from MEDIA. Everything else falls through.
 */
[_QW_PLN] = LAYOUT(
    _______, _______, _______, _______, _______, _______,                     _______, _______, _______, _______, _______, _______,
    _______, _______, _______, _______, _______, _______,                     _______, _______, _______, _______, _______, _______,
    _______, _______, _______, _______, KC_F,    _______,                     _______, KC_J,    _______, _______, _______, _______,
    _______, _______, _______, _______, _______, _______, _______,   _______, _______, _______, _______, _______, _______, _______,
                      _______, _______, _______, _______, _______,   _______, _______, _______, _______, _______
),
[_DH_PLN] = LAYOUT(
    _______, _______, _______, _______, _______, _______,                     _______, _______, _______, _______, _______, _______,
    _______, _______, _______, _______, _______, _______,                     _______, _______, _______, _______, _______, _______,
    _______, _______, _______, _______, KC_T,    _______,                     _______, KC_N,    _______, _______, _______, _______,
    _______, _______, _______, _______, _______, _______, _______,   _______, _______, _______, _______, _______, _______, _______,
                      _______, _______, _______, _______, _______,   _______, _______, _______, _______, _______
),
/*
 * OPT_DH - on the QWERTY base, holding Opt (without Cmd) turns the letters into Colemak-DH. AeroSpace and herdr
 * bindings are Opt + a key position (focus on N E I O, workspaces on the left hand), and this keeps every position
 * sending the same letter on both layouts. Remove once QWERTY is gone.
 */
[_OPT_DH] = LAYOUT(
    _______, _______, _______, _______, _______, _______,                     _______, _______, _______, _______, _______, _______,
    _______, _______, _______, KC_F,    KC_P,    KC_B,                        KC_J,    KC_L,    KC_U,    KC_Y,    KC_QUOT, _______,
    _______, _______, OPT_R,   CMD_S,   KC_T,    _______,                     KC_M,    KC_N,    CMD_E,   OPT_I,   CTL_O,   _______,
    _______, _______, _______, _______, KC_D,    KC_V,    _______,   _______, KC_K,    KC_H,    _______, _______, _______, _______,
                      _______, _______, _______, _______, _______,   _______, _______, _______, _______, _______
),
/*
 * NAV - hold Space: arrows on the right hand's four home keys (Miryoku's placement: no reach to the inner column).
 * The left home row is plain Ctl/Opt/Cmd/Shift here, the first three in the same places as on the letters, so
 * Opt+arrow (word), Cmd+arrow (line) and Shift+arrow (select) are quick.
 * Caps, in Miryoku's spot left of the arrows: tap for Caps Word (capitals until the next space or punctuation; - types
 * _ meanwhile), double-tap for Caps Lock. A tap while Caps Lock is on turns it off.
 * F1-F10 run across the two halves, F11 and F12 sit at either end (Miryoku keeps them on a layer of their own).
 * ,-----------------------------------------.                    ,-----------------------------------------.
 * |      |      |      |      |      |      |                    |      |      |      |      |      |      |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * | F11  |  F1  |  F2  |  F3  |  F4  |  F5  |                    |  F6  |  F7  |  F8  |  F9  | F10  | F12  |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |      | Ctrl | Opt  | Cmd  | Shift|      |-------.    ,-------| Caps | Left | Down |  Up  | Right|      |
 * |------+------+------+------+------+------|       |    |       |------+------+------+------+------+------|
 * |Shift |      |      |ChgPrv|ChgNxt|      |-------|    |-------|      | Home | PgDn | PgUp | End  | Shift|
 * `-----------------------------------------/       /     \      \-----------------------------------------'
 *            |      |      |      | held | /       /       \      \  |      |      |      |      |
 *            `----------------------------------'           '------''---------------------------'
 */
[_NAV] = LAYOUT(
    _______, _______, _______, _______, _______, _______,                     _______, _______, _______, _______, _______, _______,
    KC_F11,  KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,                       KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_F12,
    _______, KC_LCTL, KC_LOPT, KC_LCMD, KC_LSFT, XXXXXXX,                     CAPS_TD, KC_LEFT, KC_DOWN, KC_UP,   KC_RGHT, XXXXXXX,
    _______, XXXXXXX, XXXXXXX, CHG_PRV, CHG_NXT, XXXXXXX, _______,   _______, XXXXXXX, KC_HOME, KC_PGDN, KC_PGUP, KC_END,  _______,
                      _______, _______, _______, NAV_HLD, _______,   _______, _______, _______, _______, _______
),
/*
 * SYM - hold Enter. Every key is the one in the same place on NUM with Shift held, except the ( ) thumbs. The right
 * home row is plain Shift/Cmd/Opt/Ctrl. Ctrl-B (herdr) is the right pinky held + B.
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
[_SYM] = LAYOUT(
    _______, _______, _______, _______, _______, _______,                     _______, _______, _______, _______, _______, _______,
    _______, KC_LCBR, KC_AMPR, KC_ASTR, KC_LPRN, KC_RCBR,                     XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, _______,
    _______, KC_COLN, KC_DLR,  KC_PERC, KC_CIRC, KC_PLUS,                     XXXXXXX, KC_RSFT, KC_RCMD, KC_ROPT, KC_RCTL, XXXXXXX,
    _______, KC_TILD, KC_EXLM, KC_AT,   KC_HASH, KC_PIPE, _______,   _______, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, _______,
                      _______, _______, KC_LPRN, KC_RPRN, KC_UNDS,   SYM_HLD, _______, _______, _______, _______
),
/*
 * NUM - hold Bspc. A numpad for the left hand, 0 on the Space thumb; the right home row is plain Shift/Cmd/Opt/Ctrl.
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
[_NUM] = LAYOUT(
    _______, _______, _______, _______, _______, _______,                     _______, _______, _______, _______, _______, _______,
    _______, KC_LBRC, KC_7,    KC_8,    KC_9,    KC_RBRC,                     XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, _______,
    _______, KC_SCLN, KC_4,    KC_5,    KC_6,    KC_EQL,                      XXXXXXX, KC_RSFT, KC_RCMD, KC_ROPT, KC_RCTL, XXXXXXX,
    _______, KC_GRV,  KC_1,    KC_2,    KC_3,    KC_BSLS, _______,   _______, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, _______,
                      _______, _______, KC_DOT,  KC_0,    KC_MINS,   _______, NUM_HLD, _______, _______, _______
),
/*
 * MEDIA - hold Esc. Laid out like Miryoku's MEDIA layer: the layouts sit where it has its own layout switches, the
 * left home row is plain Ctl/Opt/Cmd/Shift as on NAV, and Shift + an RGB key runs it backwards. Prev/Next are the
 * macOS media keys: tap to skip, hold to seek (the other kind seeks in Spotify on local files).
 * IdxSft switches index-finger Shift off or back on (saved, so it survives unplugging; on to start with).
 * ,-----------------------------------------.                    ,-----------------------------------------.
 * |      |      |      |      |      |      |                    |      |      |      |      |      |      |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |      | Boot |      |IdxSft|QWERTY|COLMAK|                    |RGBTog|Effect| Hue+ | Sat+ | Bri+ |      |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |      | Ctrl | Opt  | Cmd  | Shift|      |-------.    ,-------|      | Prev | Vol- | Vol+ | Next |      |
 * |------+------+------+------+------+------|       |    |       |------+------+------+------+------+------|
 * |      |      |      |      |      |      |-------|    |-------|      |      |      |      |      |      |
 * `-----------------------------------------/       /     \      \-----------------------------------------'
 *            |      |      |      |      | /       /       \      \  | Play |      |      |      |
 *            `----------------------------------'           '------''---------------------------'
 */
[_MEDIA] = LAYOUT(
    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,                     XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
    XXXXXXX, QK_BOOT, XXXXXXX, IDX_SFT, QWERTY,  COLEMAK,                     RM_TOGG, RM_NEXT, RM_HUEU, RM_SATU, RM_VALU, XXXXXXX,
    XXXXXXX, KC_LCTL, KC_LOPT, KC_LCMD, KC_LSFT, XXXXXXX,                     XXXXXXX, KC_MRWD, KC_VOLD, KC_VOLU, KC_MFFD, XXXXXXX,
    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, _______,   _______, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
                      _______, _______, MED_HLD, _______, _______,   _______, KC_MPLY, _______, _______, _______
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

tap_dance_action_t tap_dance_actions[] = {
    [TD_CAPS] = ACTION_TAP_DANCE_FN_ADVANCED(caps_tap, NULL, NULL),
};

// QMK keeps 4 bytes of EEPROM for the keymap's own settings. They start out zero, so index Shift starts out on.
typedef union {
    uint32_t raw;
    struct {
        bool index_shift_off;
    };
} user_config_t;

static user_config_t user_config;

// Lays the plain-letters overlay for `base` over it while index Shift is off (and neither while it's on).
static void update_index_shift_for(uint8_t base) {
    layer_off(_QW_PLN);
    layer_off(_DH_PLN);
    if (user_config.index_shift_off) layer_on(base == _COLEMAK ? _DH_PLN : _QW_PLN);
}

static void update_index_shift(void) {
    update_index_shift_for(get_highest_layer(default_layer_state));
}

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
    if (keycode == IDX_SFT) {
        if (record->event.pressed) {
            user_config.index_shift_off = !user_config.index_shift_off;
            eeconfig_update_user(user_config.raw);
            update_index_shift();
        }
        return false; // handled, nothing to send to the computer
    }
    return true;
}

// Switching layouts on MEDIA moves the plain-letters overlay over to the new one.
layer_state_t default_layer_state_set_user(layer_state_t state) {
    update_index_shift_for(get_highest_layer(state));
    return state;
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
    user_config.raw = eeconfig_read_user();
    update_index_shift();
}

void housekeeping_task_user(void) {
    oled_housekeeping_user();
}

// build.py sends "BOOT" over raw HID to put a half into its bootloader for flashing, instead of a RESET double-tap
void raw_hid_receive(uint8_t *data, uint8_t length) {
    if (length >= 4 && memcmp(data, "BOOT", 4) == 0) reset_keyboard();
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
    [_QW_PLN]  = { ENCODER_CCW_CW(_______, _______), ENCODER_CCW_CW(_______, _______) },
    [_DH_PLN]  = { ENCODER_CCW_CW(_______, _______), ENCODER_CCW_CW(_______, _______) },
    [_OPT_DH]  = { ENCODER_CCW_CW(_______, _______), ENCODER_CCW_CW(_______, _______) },
    [_NAV]     = { ENCODER_CCW_CW(_______, _______), ENCODER_CCW_CW(KC_MRWD, KC_MFFD) },
    [_SYM]     = { ENCODER_CCW_CW(_______, _______), ENCODER_CCW_CW(_______, _______) },
    [_NUM]     = { ENCODER_CCW_CW(_______, _______), ENCODER_CCW_CW(_______, _______) },
    [_MEDIA]   = { ENCODER_CCW_CW(RM_VALD, RM_VALU), ENCODER_CCW_CW(RM_SPDD, RM_SPDU) },
};
#endif
