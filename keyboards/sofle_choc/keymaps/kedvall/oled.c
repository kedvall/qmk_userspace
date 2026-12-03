// Copyright 2026 Kanyon
// SPDX-License-Identifier: GPL-2.0-or-later
//
// OLED screens (128x32 each, horizontal):
//   Left  = status panel: big layer name, Caps, tapped special keys, held modifiers, RGB effect while changing it.
//   Right = cheat sheet for the held layer, or the base layout's letters.
//
// Only the half plugged into USB (the "master") runs the keymap. QMK's SPLIT_*
// options in config.h copy layer/mods/caps/RGB settings to the other half; the
// special-key flash is sent over with a small custom transaction below.
//
// Drawing goes into our own 512-byte framebuffer, which is then copied into
// QMK's OLED buffer. QMK only re-sends bytes that changed, so redrawing
// everything every frame is cheap.
// Included from keymap.c (needs its layer names), not compiled on its own.
#include <string.h>
#include "transactions.h"
#include "oled_font.h"

// ---------------------------------------------------------------------------
// Data shared between halves
// ---------------------------------------------------------------------------

// Keys on the left screen's tap row, in screen order (see special_key in keymap.c)
enum special_key { SK_NONE, SK_ESC, SK_TAB, SK_SPC, SK_ENT, SK_BSPC, SK_DEL, SK_COUNT };

// What the master sends to the other half. Layer, mods, caps and RGB are
// already synced by QMK; this is just the extra state that's ours.
typedef struct {
    uint8_t special_key;
    uint8_t special_count; // bumped on every special key press, so repeats of the same key re-flash
    bool    screen_on;  // whether the master's screen is on
    bool    caps_word;  // only the master knows; QMK doesn't sync it
} oled_sync_t;

static oled_sync_t sync_state;
static uint32_t    special_timers[SK_COUNT]; // when each tap-row key was last pressed

static void sync_slave_handler(uint8_t in_len, const void *in_data, uint8_t out_len, void *out_data) {
    if (in_len == sizeof(sync_state)) memcpy(&sync_state, in_data, sizeof(sync_state));
}

static void cheat_init(void);

void oled_post_init_user(void) {
    // QMK sets the screen up once at boot, and the left one misses it after every other reset button press: the
    // screens redraw constantly, so the reset lands mid-update and the setup only flushes what the screen was
    // waiting for. A second setup then gets through. (The other half already re-runs its screen's setup whenever
    // it looks dark; see oled_housekeeping_user.)
    if (is_keyboard_master()) oled_init(OLED_ROTATION_0);

    transaction_register_rpc(USER_SYNC_OLED, sync_slave_handler);
    cheat_init();
}

void oled_special_pressed(uint8_t key) {
    sync_state.special_key = key;
    sync_state.special_count++;
}

void oled_housekeeping_user(void) {
    // Master: send our state to the other half when it changes (and once a second anyway).
    if (is_keyboard_master()) {
        static oled_sync_t last_sent;
        static uint32_t    last_sync;
        sync_state.screen_on = is_oled_on();
        sync_state.caps_word = is_caps_word_on();
        if (memcmp(&sync_state, &last_sent, sizeof(sync_state)) != 0 || timer_elapsed32(last_sync) > 1000) {
            if (transaction_rpc_send(USER_SYNC_OLED, sizeof(sync_state), &sync_state)) {
                last_sent = sync_state;
                last_sync = timer_read32();
            }
        }
    } else {
        // Other half: after a long sleep this screen sometimes stays dark when the
        // master's comes back, and only a reset fixed it. So whenever the master's
        // screen turns on, re-send the screen's full setup instead of just "display
        // on", and keep retrying every 2 s if this screen still reports off.
        static bool     master_was_on;
        static uint32_t last_reinit;
        if (sync_state.screen_on && (!master_was_on || (!is_oled_on() && timer_elapsed32(last_reinit) > 2000))) {
            oled_init(OLED_ROTATION_0);
            last_reinit = timer_read32();
        }
        master_was_on = sync_state.screen_on;
    }

    // Both halves: start a special-key flash when its counter changes.
    static uint8_t specials_seen;
    if (sync_state.special_count != specials_seen) {
        specials_seen = sync_state.special_count;
        if (sync_state.special_key < SK_COUNT) special_timers[sync_state.special_key] = timer_read32();
    }
}

// ---------------------------------------------------------------------------
// Drawing helpers. Screen = 128 columns x 4 "pages"; each page is 8 pixels
// tall and each byte is one 1x8 column (bit 0 = top pixel).
// ---------------------------------------------------------------------------

#define SCREEN_W 128
#define PAGES 4
static uint8_t fb[SCREEN_W * PAGES];

// Key icons living in oled_font.h (0x18-0x1F are standard code page 437 arrows)
#define G_CMD 0x01
#define G_OPT 0x02
#define G_CTL 0x03
#define G_SFT 0x04
#define G_CAPS 0x05
#define G_BSPC 0x06
#define G_ESC 0x0B
#define G_DEL 0x0E
#define G_TAB 0x0F
#define G_UP 0x18
#define G_DOWN 0x19
#define G_RGHT 0x1A
#define G_LEFT 0x1B
#define G_PGUP 0x1E // ▲
#define G_PGDN 0x1F // ▼
#define G_PLAY 0x10 // ►
#define G_PREV 0x11 // ◄
#define INV 0x80    // cheat sheet: draw this cell inverted (white box)

static void put_col(int x, int page, uint8_t bits) {
    if (x >= 0 && x < SCREEN_W && page >= 0 && page < PAGES) fb[page * SCREEN_W + x] = bits;
}

static uint8_t glyph_col(uint8_t c, uint8_t i) {
    return pgm_read_byte(&oled_font[(c & 0x7F) * 6 + i]);
}

static void draw_char(int x, int page, uint8_t c, bool inverted) {
    for (uint8_t i = 0; i < 6; i++) {
        uint8_t b = glyph_col(c, i);
        put_col(x + i, page, inverted ? ~b : b);
    }
}

static int draw_str(int x, int page, const char *s, bool inverted) {
    for (; *s; s++, x += 6) draw_char(x, page, (uint8_t)*s, inverted);
    return x;
}

// The left screen is split into three equal rows instead of the four 8-pixel pages: 10 pixels each, 1 apart. Text sits
// 1 pixel down in its row, so a boxed (inverted) label gets a margin above and below.
#define ROW_H 11

// ORs a column of up to 16 pixels into the framebuffer, starting `y` pixels down. The buffer is cleared every frame.
static void put_bits(int x, int y, uint16_t bits) {
    if (x < 0 || x >= SCREEN_W) return;
    for (uint8_t i = 0; i < 16; i++) {
        int py = y + i;
        if ((bits >> i) & 1 && py >= 0 && py < PAGES * 8) fb[(py / 8) * SCREEN_W + x] |= 1 << (py % 8);
    }
}

static void row_char(int x, uint8_t row, uint8_t c, bool inverted) {
    for (uint8_t i = 0; i < 6; i++) {
        uint16_t b = (uint16_t)glyph_col(c, i) << 1;
        put_bits(x + i, row * ROW_H, inverted ? ~b & 0x3FF : b);
    }
}

static int row_str(int x, uint8_t row, const char *s, bool inverted) {
    for (; *s; s++, x += 6) row_char(x, row, (uint8_t)*s, inverted);
    return x;
}

// Like row_str, but squeezes out the gap between letters when the text wouldn't fit across the screen otherwise.
static void row_str_fit(int x, uint8_t row, const char *s) {
    int step = (int)strlen(s) * 6 > SCREEN_W - x ? 5 : 6;
    for (; *s; s++, x += step) row_char(x, row, (uint8_t)*s, false);
}

// Text in a box: inverted with a one-pixel margin all round when `on`, plain otherwise. `icon`, if not 0, goes first
// with a pixel of space after it.
static void row_label(int x, uint8_t row, uint8_t icon, const char *s, bool on) {
    if (on) put_bits(x, row * ROW_H, 0x3FF);
    x++;
    if (icon) {
        row_char(x, row, icon, on);
        if (on) put_bits(x + 6, row * ROW_H, 0x3FF);
        x += 7;
    }
    int end = row_str(x, row, s, on);
    if (on) put_bits(end, row * ROW_H, 0x3FF);
}

// ---------------------------------------------------------------------------
// Left screen: status panel
//
//   COLEMAK           CAPS     <- the held layer, or the base layout when none is; CAPS or WORD while on
//   esc tab spc ent bsp del    <- boxed for a moment when tapped
//   ⌃ctl  ⌥opt  ⌘cmd  ⇧sft     <- boxed while held; in the left home row's order, pinky to index
//
// For a moment after any RGB setting changes, the top two rows show the effect and its values instead.
// ---------------------------------------------------------------------------

// Draws the RGB effect and returns true while an RGB change is recent. Watching the settings rather than the keys
// also catches the knob on MEDIA, and works on the half that isn't plugged in (QMK syncs the settings).
static bool render_rgb_change(void) {
    static uint8_t  last[6];
    static bool     have_last, changed;
    static uint32_t changed_at;
    uint8_t now[6] = {rgb_matrix_is_enabled(), rgb_matrix_get_mode(), rgb_matrix_get_hue(),
                      rgb_matrix_get_sat(),    rgb_matrix_get_val(),  rgb_matrix_get_speed()};
    if (memcmp(now, last, sizeof(now)) != 0) {
        if (have_last) { // not at startup, when the first settings arrive
            changed    = true;
            changed_at = timer_read32();
        }
        memcpy(last, now, sizeof(now));
        have_last = true;
    }
    if (!changed || timer_elapsed32(changed_at) > 1500) return false;

    if (!now[0]) {
        row_str(0, 0, "RGB OFF", false);
        return true;
    }
    char name[24];
    strncpy(name, rgb_matrix_get_mode_name(now[1]), sizeof(name) - 1);
    name[sizeof(name) - 1] = 0;
    for (char *c = name; *c; c++) {
        if (*c == '_') *c = ' ';
    }
    row_str_fit(0, 0, name);

    static const char labels[][5] = {"H", " S", " V", " SPD"};
    int x = 0;
    for (uint8_t i = 0; i < 4; i++) {
        x = row_str(x, 1, labels[i], false);
        x = row_str(x, 1, get_u8_str(now[2 + i], ' '), false); // padded, so the numbers don't shift as they change
    }
    return true;
}

static const char *layer_name(uint8_t layer) {
    switch (layer) {
        case _COLEMAK: return "COLEMAK";
        case _TAP:     return "TAP";
        case _NAV:     return "NAV";
        case _MOUSE:   return "MOUSE";
        case _MEDIA:   return "MEDIA";
        case _NUM:     return "NUM";
        case _SYM:     return "SYM";
        case _FUN:     return "FUN";
        case _BUTTON:  return "BUTTON";
        default:       return "QWERTY";
    }
}

// The layer in charge: the highest one held, or the base layer, which a layer lock can also make NAV, NUM and so on.
// OPT_DH isn't a layer you choose, so it doesn't count.
static uint8_t current_layer(void) {
    return get_highest_layer((layer_state | default_layer_state) & ~((layer_state_t)1 << _OPT_DH));
}

static void render_status(void) {
    if (!render_rgb_change()) {
        row_str(1, 0, layer_name(current_layer()), false);

        if (host_keyboard_led_state().caps_lock) {
            row_label(SCREEN_W - 4 * 6 - 2, 0, 0, "CAPS", true);
        } else if (sync_state.caps_word) {
            row_label(SCREEN_W - 4 * 6 - 2, 0, 0, "WORD", true);
        }

        static const char tap_labels[][4] = {
            [SK_ESC] = "esc", [SK_TAB] = "tab", [SK_SPC] = "spc", [SK_ENT] = "ent", [SK_BSPC] = "bsp", [SK_DEL] = "del",
        };
        for (uint8_t key = SK_ESC; key < SK_COUNT; key++) {
            bool flashing = timer_elapsed32(special_timers[key]) < 150;
            row_label(1 + (key - SK_ESC) * 21, 1, 0, tap_labels[key], flashing);
        }
    }

    static const struct {
        uint8_t mask;
        uint8_t icon;
        char    label[4];
    } mods[] = {
        {MOD_MASK_CTRL, G_CTL, "ctl"},
        {MOD_MASK_ALT, G_OPT, "opt"},
        {MOD_MASK_GUI, G_CMD, "cmd"},
        {MOD_MASK_SHIFT, G_SFT, "sft"},
    };
    uint8_t held = get_mods() | get_oneshot_mods();
    for (uint8_t i = 0; i < 4; i++) row_label(i * 32 + 2, 2, mods[i].icon, mods[i].label, held & mods[i].mask);
}

// ---------------------------------------------------------------------------
// Right screen: cheat sheets, read from the keymap itself. One cell per key, 4 rows x 12 keys, laid out like the
// keyboard (6 left, gap, 6 right). A faint dot marks a key that does nothing or falls through to the base layer.
// ---------------------------------------------------------------------------

// Which cell each key is drawn in: row * 12 + column + 1, or THUMB + n for thumb n (left outer to right outer).
// Knob clicks (0) aren't drawn.
#define THUMB 0x80
static const uint8_t cheat_cells[MATRIX_ROWS][MATRIX_COLS] = LAYOUT(
     1,  2,  3,  4,  5,  6,                         7,  8,  9, 10, 11, 12,
    13, 14, 15, 16, 17, 18,                        19, 20, 21, 22, 23, 24,
    25, 26, 27, 28, 29, 30,                        31, 32, 33, 34, 35, 36,
    37, 38, 39, 40, 41, 42,  0,                 0, 43, 44, 45, 46, 47, 48,
        THUMB + 0, THUMB + 1, THUMB + 2, THUMB + 3, THUMB + 4,
        THUMB + 5, THUMB + 6, THUMB + 7, THUMB + 8, THUMB + 9
);
static keypos_t cell_pos[4][12], thumb_pos[10];

static void cheat_init(void) {
    for (uint8_t r = 0; r < MATRIX_ROWS; r++) {
        for (uint8_t c = 0; c < MATRIX_COLS; c++) {
            uint8_t cell = cheat_cells[r][c];
            if (cell & THUMB) {
                thumb_pos[cell & ~THUMB] = MAKE_KEYPOS(r, c);
            } else if (cell) {
                cell_pos[(cell - 1) / 12][(cell - 1) % 12] = MAKE_KEYPOS(r, c);
            }
        }
    }
}

static uint16_t cell_keycode(uint8_t layer, uint8_t row, uint8_t col) {
    return keymap_key_to_keycode(layer, cell_pos[row][col]);
}

// What a key shows: the character it types, an icon, or a boxed letter (INV) for keys that do something other than
// type. 0 = nothing. Characters come from QMK's own table for SEND_STRING (character -> key + Shift), read backwards.
static uint8_t cheat_glyph(uint16_t kc) {
    if (IS_QK_MOD_TAP(kc)) kc = QK_MOD_TAP_GET_TAP_KEYCODE(kc);
    if (IS_QK_LAYER_TAP(kc)) kc = QK_LAYER_TAP_GET_TAP_KEYCODE(kc);
    switch (kc) {
        case KC_NO:
        case KC_TRNS:   return 0;
        case KC_A ... KC_Z: return 'A' + (kc - KC_A);
        case KC_F1 ... KC_F12: return 'F'; // a lone one; rows of them are written out (see cheat_fkey_text)
        case KC_LEFT:   return G_LEFT;
        case KC_DOWN:   return G_DOWN;
        case KC_UP:     return G_UP;
        case KC_RGHT:   return G_RGHT;
        case KC_PGUP:   return G_PGUP;
        case KC_PGDN:   return G_PGDN;
        case KC_HOME:   return 'H';
        case KC_END:    return 'E';
        case KC_INS:    return 'I';
        case KC_PSCR:   return 'P';
        case KC_SCRL:   return 'L';
        case KC_PAUS:   return 'B'; // Pause/Break
        case KC_APP:    return 'A';
        case MS_LEFT:   return G_LEFT; // on MOUSE, the arrows move the pointer
        case MS_DOWN:   return G_DOWN;
        case MS_UP:     return G_UP;
        case MS_RGHT:   return G_RGHT;
        case MS_WHLU:   return G_PGUP; // and these scroll
        case MS_WHLD:   return G_PGDN;
        case MS_WHLL:   return '<';
        case MS_WHLR:   return '>';
        case MS_BTN1:   return '1';
        case MS_BTN2:   return '2';
        case MS_BTN3:   return '3';
        case KC_ESC:    return G_ESC;
        case KC_TAB:    return G_TAB;
        case KC_BSPC:   return G_BSPC;
        case KC_DEL:    return G_DEL;
        case KC_LCTL:
        case KC_RCTL:   return G_CTL;
        case KC_LALT:
        case KC_RALT:   return G_OPT;
        case KC_LGUI:
        case KC_RGUI:   return G_CMD;
        case KC_LSFT:
        case KC_RSFT:   return G_SFT;
        case KC_MPRV:
        case KC_MRWD:   return G_PREV;
        case KC_MNXT:
        case KC_MFFD:   return G_PLAY;
        case KC_MPLY:   return 'p';
        case KC_VOLD:   return '-';
        case KC_VOLU:   return '+';
        case KC_MUTE:   return 'x';
        case KC_MSTP:   return 's';
        case RM_TOGG:   return '*';
        case RM_NEXT:   return '>';
        case RM_PREV:   return '<';
        case RM_HUEU:   return 'H';
        case RM_HUED:   return 'h';
        case RM_SATU:   return 'S';
        case RM_SATD:   return 's';
        case RM_VALU:   return 'B'; // brightness
        case RM_VALD:   return 'b';
        case DT_BOOT:   return '!' | INV; // the double-tap keys, boxed
        case DT_BASE:   return 'C' | INV;
        case DT_EXTR:   return 'Q' | INV;
        case DT_TAP:    return 'T' | INV;
        case DT_NAV:
        case DT_MOUS:
        case DT_MED:
        case DT_NUM:
        case DT_SYM:
        case DT_FUN:    return 'L' | INV; // layer lock
        case CPY_OUT:   return 'Y' | INV; // copy the last command's output
        case SCRNSHT:   return '5' | INV; // the screenshot toolbar
        case CAPS_TD:   return 'W' | INV; // Caps Word, or Caps Lock on a double-tap
        case CHG_PRV:   return '<' | INV;
        case CHG_NXT:   return '>' | INV;
    }
    bool shifted = false;
    if (IS_QK_MODS(kc)) {
        uint8_t mods = QK_MODS_GET_MODS(kc) & 0x0F; // without the left/right bit
        kc           = QK_MODS_GET_BASIC_KEYCODE(kc);
        if (mods != MOD_LSFT) return (cheat_glyph(kc) & ~INV) | INV; // a shortcut like Ctrl-B: its key, boxed
        shifted = true;
    }
    for (uint8_t c = '!'; c < 0x7F; c++) {
        bool c_shifted = (pgm_read_byte(&ascii_to_shift_lut[c / 8]) >> (c % 8)) & 1;
        if (pgm_read_byte(&ascii_to_keycode_lut[c]) == kc && c_shifted == shifted) return c;
    }
    return '?'; // not in this list yet
}

static char *append_str(char *p, const char *s) {
    while (*s) *p++ = *s++;
    *p = 0;
    return p;
}

static char *append_num(char *p, uint8_t n) {
    if (n >= 10) *p++ = '0' + n / 10;
    *p++ = '0' + n % 10;
    *p   = 0;
    return p;
}

// A half-row with three or more F-keys is written out as text ("F11 F1-5"): F10 doesn't fit in a cell.
static bool cheat_fkey_text(uint8_t layer, uint8_t row, uint8_t half, char *out) {
    uint8_t fkeys = 0;
    for (uint8_t i = 0; i < 6; i++) {
        uint16_t kc = cell_keycode(layer, row, half * 6 + i);
        if (kc >= KC_F1 && kc <= KC_F12) fkeys++;
    }
    if (fkeys < 3) return false;

    char *p = out;
    *p      = 0;
    for (uint8_t i = 0; i < 6;) {
        uint16_t kc  = cell_keycode(layer, row, half * 6 + i);
        uint8_t  run = 1;
        if (kc >= KC_F1 && kc <= KC_F12) {
            while (i + run < 6 && cell_keycode(layer, row, half * 6 + i + run) == kc + run && kc + run <= KC_F12) run++;
            if (run < 3) run = 1; // only longer runs become a range
            if (p != out) *p++ = ' ';
            *p++ = 'F';
            p    = append_num(p, kc - KC_F1 + 1);
            if (run > 1) {
                *p++ = '-';
                p    = append_num(p, kc - KC_F1 + run);
            }
        } else {
            uint8_t g = cheat_glyph(kc) & ~INV;
            if (g) {
                if (p != out) *p++ = ' ';
                *p++ = g;
                *p   = 0;
            }
        }
        i += run;
    }
    return true;
}

// The thumb keys as text ("thumb ( ) _"), for a half whose number row is otherwise empty.
static bool cheat_thumb_text(uint8_t layer, uint8_t half, char *out) {
    char *p   = append_str(out, "thumb");
    bool  any = false;
    for (uint8_t i = 0; i < 5; i++) {
        uint8_t g = cheat_glyph(keymap_key_to_keycode(layer, thumb_pos[half * 5 + i])) & ~INV;
        if (g) {
            *p++ = ' ';
            *p++ = g;
            *p   = 0;
            any  = true;
        }
    }
    return any;
}

static bool cheat_half_empty(uint8_t layer, uint8_t row, uint8_t half) {
    for (uint8_t i = 0; i < 6; i++) {
        if (cheat_glyph(cell_keycode(layer, row, half * 6 + i))) return false;
    }
    return true;
}

static void draw_cell(uint8_t col, uint8_t row, uint8_t glyph) {
    int x = col < 6 ? 2 + col * 10 : 70 + (col - 6) * 10;
    if (!glyph) {
        put_col(x + 2, row, 0x10); // faint dot marks the key position
        return;
    }
    bool inverted = glyph & INV;
    if (inverted) put_col(x - 1, row, 0xFF);
    draw_char(x, row, glyph & ~INV, inverted);
}

// A base layout shows only its letter block: the number row and outer columns are the same on every layout.
static void render_cheat(uint8_t layer, bool base) {
    char text[24];
    for (uint8_t row = 0; row < 4; row++) {
        for (uint8_t half = 0; half < 2; half++) {
            if (!base && (cheat_fkey_text(layer, row, half, text) ||
                          (row == 0 && cheat_half_empty(layer, 0, half) && cheat_thumb_text(layer, half, text)))) {
                draw_str(half ? 70 : 2, row, text, false);
                continue;
            }
            for (uint8_t i = 0; i < 6; i++) {
                bool shown = !base || (row > 0 && i != (half ? 5 : 0));
                draw_cell(half * 6 + i, row, shown ? cheat_glyph(cell_keycode(layer, row, half * 6 + i)) : 0);
            }
        }
    }
}

static void render_right(void) {
    uint8_t layer = current_layer();
    if (layer > _OPT_DH) { // a held (or locked) layer: they all come after the bases and OPT_DH
        render_cheat(layer, false);
    } else {
        render_cheat(get_highest_layer(default_layer_state), true);
    }
}

bool oled_task_user(void) {
    memset(fb, 0, sizeof(fb));
    if (is_keyboard_left()) {
        render_status();
    } else {
        render_right();
    }
    for (uint16_t i = 0; i < sizeof(fb); i++) oled_write_raw_byte(fb[i], i);
    return false; // skip the keyboard's default logo
}
