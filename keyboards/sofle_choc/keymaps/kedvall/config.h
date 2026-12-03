/* Copyright 2023 Brian Low
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */
#pragma once

// Enabling this option changes the startup behavior to listen for an
// active USB communication to delegate which part is master and which
// is slave. With this option enabled and theres’s USB communication,
// then that half assumes it is the master, otherwise it assumes it
// is the slave.
//
// I've found this helps with some ProMicros where the slave does not boot
#define SPLIT_USB_DETECT

#define RGB_MATRIX_SLEEP     // turn off effects when suspended
#define SPLIT_TRANSPORT_MIRROR             // If LED_MATRIX_KEYPRESSES or LED_MATRIX_KEYRELEASES is enabled, you also will want to enable SPLIT_TRANSPORT_MIRROR
#define RGB_MATRIX_MAXIMUM_BRIGHTNESS 100  // limits maximum brightness of LEDs (max 255). Higher may cause the controller to crash.

// ---- Home-row mods (tap for the letter, hold for Ctrl/Opt/Cmd) ----
// A key held on its own longer than this is the modifier. Long enough for a slow pinky or a hesitant letter.
#define TAPPING_TERM 250
// Also the modifier if another key is pressed AND released while it's down (hold Cmd, tap C, let go), however
// quick. Rolls, where the home-row key comes up first, stay letters.
#define PERMISSIVE_HOLD
// ...but only with a key on the other hand: same-hand rolls like "as" or "df" always stay letters. Same-hand
// shortcuts still work by holding the modifier past TAPPING_TERM first. Hands are set in keymap.c.
#define CHORDAL_HOLD
// Mid-typing (within 150 ms of the previous letter or Space) a home-row key is a letter straight away: no lag and
// no accidental modifiers. Pause briefly before a shortcut.
#define FLOW_TAP_TERM 150

// ---- VIA: it keeps 4 layers unless told otherwise, and KeyPeek shows only what VIA has ----
#define DYNAMIC_KEYMAP_LAYER_COUNT 11

// ---- MOUSE layer: Miryoku's pointer settings, quicker to start and to reach full speed than QMK's ----
#define MOUSEKEY_DELAY 0
#define MOUSEKEY_INTERVAL 16
#define MOUSEKEY_WHEEL_DELAY 0
#define MOUSEKEY_MAX_SPEED 6
#define MOUSEKEY_TIME_TO_MAX 64

// ---- OLEDs (see oled.c) ----
// Screens stay on for 30 min after the last keypress. They also switch off
// whenever the Mac sleeps (USB suspend), so this only matters while it's awake.
#define OLED_TIMEOUT 1800000

// Share state with the half that isn't plugged in, so its screen can show it.
#define SPLIT_LAYER_STATE_ENABLE // current layer + QWERTY/Colemak
#define SPLIT_MODS_ENABLE        // held Cmd/Opt/Ctrl/Shift
#define SPLIT_LED_STATE_ENABLE   // Caps Lock
#define SPLIT_OLED_ENABLE        // both screens wake/sleep together
#define SPLIT_TRANSACTION_IDS_USER USER_SYNC_OLED // our own data: special-key flash, Caps Word

// The left screen shows the RGB effect's name while you change it
#define RGB_MATRIX_MODE_NAME_ENABLE
