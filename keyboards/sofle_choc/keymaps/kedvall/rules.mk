ENCODER_MAP_ENABLE = yes

# Controller is an RP2040 board (Helios clone) in place of a Pro Micro
CONVERT_TO = rp2040_ce

# Lets build.py send a half into its bootloader over USB, so flashing needs no RESET double-tap
RAW_ENABLE = yes

# NAV's Caps key: tap for capitals for one word, double-tap for Caps Lock
CAPS_WORD_ENABLE = yes
TAP_DANCE_ENABLE = yes

# W + E pressed together = Q (see keymap.c)
COMBO_ENABLE = yes
