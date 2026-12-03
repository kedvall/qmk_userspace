#!/usr/bin/env python3
"""Draws keymap.svg, one diagram per layer, from keymap.c with keymap-drawer.

Run it after changing keymap.c. Labels and drawing settings live in keymap_drawer.yaml.
"""
import json
import re
import subprocess
from pathlib import Path

HERE = Path(__file__).resolve().parent
KEYMAP_DRAWER = ['uvx', '--from', 'keymap-drawer', 'keymap', '-c', str(HERE / 'keymap_drawer.yaml')]
# Overlays that only repeat base keys: QWERTY's Opt (the Colemak-DH letters) and index-finger Shift (switched on MEDIA)
HIDDEN = {'OPT_DH', 'QW_SFT', 'DH_SFT'}


def layer_names(source, count):
    enum = re.search(r'enum layers\s*\{(.*?)\}', source, re.S).group(1)
    names = [name.lstrip('_') for name in re.findall(r'^\s*(_\w+)', enum, re.M)]
    if len(names) != count:
        raise SystemExit(f'{len(names)} layer names in the enum but {count} layers in keymaps[]')
    return names


def main():
    keymap_c = HERE / 'keymap.c'
    # c2json's preprocessor mode fails on this keymap, so keys keep the names they have in keymap.c (VOICE, CTL_A)
    keymap_json = subprocess.run(
        ['qmk', 'c2json', '--no-cpp', '-kb', 'sofle_choc', '-km', 'kedvall', str(keymap_c)],
        capture_output=True, text=True, check=True,
    ).stdout
    count = len(json.loads(keymap_json)['layers'])
    names = layer_names(keymap_c.read_text(), count)
    keymap_yaml = subprocess.run(
        [*KEYMAP_DRAWER, 'parse', '-q', '-', '-c', '12', '--layer-names', *names],
        input=keymap_json, capture_output=True, text=True, check=True,
    ).stdout
    shown = [name for name in names if name not in HIDDEN]
    svg = subprocess.run(
        [*KEYMAP_DRAWER, 'draw', '-', '-s', *shown], input=keymap_yaml, capture_output=True, text=True, check=True,
    ).stdout
    (HERE / 'keymap.svg').write_text(svg)
    print(f'keymap.svg: {len(shown)} layers')


if __name__ == '__main__':
    main()
