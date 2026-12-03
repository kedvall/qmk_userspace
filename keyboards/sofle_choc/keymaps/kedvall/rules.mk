ENCODER_MAP_ENABLE = yes

# Controller is an RP2040 board (Helios clone) in place of a Pro Micro
CONVERT_TO = rp2040_ce

# For the KeyPeek overlay app: VIA lets it read the keymap, and the keypeek_layer_notify module (keymap.json) streams
# layer changes and key presses to it over raw HID while it's connected
RAW_ENABLE = yes
VIA_ENABLE = yes
# QMK's hash functions: keymap.c uses one to spot a new build
FNV_ENABLE = yes

# NAV's Caps key: tap for capitals for one word, double-tap for Caps Lock
CAPS_WORD_ENABLE = yes
TAP_DANCE_ENABLE = yes
