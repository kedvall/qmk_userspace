#!/usr/bin/env -S uv run --script
# /// script
# requires-python = ">=3.11"
# dependencies = ["hidapi"]
# ///
"""Builds the Sofle firmware, redraws keymap.svg and flashes it.

    ./build.py              build, redraw keymap.svg, flash the plugged-in half (and optionally the other)
    ./build.py --no-flash   build and redraw only
    ./build.py --compiledb  also rewrite compile_commands.json for CLion (a clean build, so slower; only needed when
                            files, includes or rules.mk change)

Labels and drawing settings for keymap.svg live in keymap_drawer.yaml. keymap.pdf is for printing: two A4 pages,
without MEDIA.

Flashing: every half plugged in over USB is sent into its bootloader over raw HID (see raw_hid_receive in keymap.c)
and flashed. Most changes only need the plugged-in half, since the other one just reports its keys. To flash the other
half too, plug it in and double-tap its RESET when asked. With both cables in, unplug one afterwards: each half then
counts as the one plugged into the computer, and they don't work as a pair.
"""
import json
import re
import subprocess
import sys
import tempfile
import threading
import time
from pathlib import Path

import hid

HERE = Path(__file__).resolve().parent
USERSPACE = HERE.parents[3]
UF2 = USERSPACE / 'sofle_choc_kedvall.uf2'
CHROME = '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome'
KEYMAP_DRAWER = ['uvx', '--from', 'keymap-drawer', 'keymap', '-c', str(HERE / 'keymap_drawer.yaml')]
# Layers that only repeat others: QWERTY's Opt overlay (the Colemak-DH letters) and TAP (QWERTY without holds)
HIDDEN = {'OPT_DH', 'TAP'}
# keymap.pdf's pages, four layers each in one column, the biggest the keys get on a portrait A4 sheet. MEDIA is left
# off to keep it to two pages; keymap.svg has it.
PRINT_PAGES = [['QWERTY', 'COLEMAK', 'SYM', 'NUM'], ['NAV', 'FUN', 'MOUSE', 'BUTTON']]
# keyboard.json's USB IDs, and QMK's raw HID interface
VID, PID = 0x424C, 0x5343
RAW_USAGE_PAGE = 0xFF60
# How long to wait for a second half in its bootloader after the first is done: time to plug it in and double-tap RESET
SECOND_HALF_WAIT = 10


def build(compiledb):
    extra = ['--compiledb'] if compiledb else []
    subprocess.run(['qmk', 'compile', *extra, '-kb', 'sofle_choc', '-km', 'kedvall'], cwd=USERSPACE, check=True)


def layer_names(source, count):
    enum = re.search(r'enum layers\s*\{(.*?)\}', source, re.S).group(1)
    names = [name.lstrip('_') for name in re.findall(r'^\s*(_\w+)', enum, re.M)]
    if len(names) != count:
        raise SystemExit(f'{len(names)} layer names in the enum but {count} layers in keymaps[]')
    return names


def draw_keymap():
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
    svg = draw(keymap_yaml, shown)
    (HERE / 'keymap.svg').write_text(svg)
    print(f'keymap.svg: {len(shown)} layers')
    # A draw_config in the keymap YAML overrides keymap_drawer.yaml's
    one_column = keymap_yaml + '\ndraw_config:\n  n_columns: 1\n'
    print_pdf([draw(one_column, layers) for layers in PRINT_PAGES])


def draw(keymap_yaml, layers):
    return subprocess.run(
        [*KEYMAP_DRAWER, 'draw', '-', '-s', *layers], input=keymap_yaml, capture_output=True, text=True, check=True,
    ).stdout


def print_pdf(svgs):
    # Browsers print an SVG at its own size, so it runs off the page. This wraps each one in a page that scales it to
    # fit one sheet.
    with tempfile.TemporaryDirectory() as tmp:
        images = ''
        for n, svg in enumerate(svgs):
            (Path(tmp) / f'page{n}.svg').write_text(svg)
            images += f'<img src="page{n}.svg">'
        page = Path(tmp) / 'keymap.html'
        page.write_text(
            '<style>@page { size: A4 portrait; margin: 0.25in } body { margin: 0 }'
            ' img { display: block; width: 100%; height: 100vh; object-fit: contain; break-after: page }</style>'
            + images
        )
        subprocess.run(
            [CHROME, '--headless', '--no-pdf-header-footer', '--allow-file-access-from-files',
             f'--print-to-pdf={HERE / "keymap.pdf"}', page.as_uri()],
            capture_output=True, check=True,
        )
    # Chrome stamps the time into the PDF, which would make it change on every build. A fixed date of the same length
    # keeps the file's internal offsets valid.
    pdf = HERE / 'keymap.pdf'
    pdf.write_bytes(re.sub(rb'\(D:\d{14}', b'(D:20000101000000', pdf.read_bytes()))
    print(f'keymap.pdf: {len(svgs)} pages')


def running_halves():
    """USB paths of the halves running our firmware. A path follows the USB port, so it stays put across a reboot."""
    return sorted({d['path'] for d in hid.enumerate(VID, PID) if d['usage_page'] == RAW_USAGE_PAGE})


def send_to_bootloader(path):
    def send():
        device = hid.device()
        device.open_path(path)
        try:
            device.write(b'\x00BOOT' + bytes(28))  # report ID 0, then the 32-byte raw HID report
        except OSError:
            pass
        finally:
            device.close()

    # The half drops off USB as it reboots, and the write or close can then block for good. Give it a second, then
    # carry on either way: the half has rebooted by then.
    thread = threading.Thread(target=send, daemon=True)
    thread.start()
    thread.join(1)


def in_bootloader():
    # picotool can hang while a half is still appearing on USB, so each check gets a few seconds at most
    try:
        return subprocess.run(['picotool', 'info'], capture_output=True, timeout=5).returncode == 0
    except subprocess.TimeoutExpired:
        return False


def wait_for(condition, timeout):
    deadline = time.monotonic() + timeout
    while not condition():
        if time.monotonic() > deadline:
            return False
        time.sleep(0.5)
    return True


def load(label):
    subprocess.run(['picotool', 'load', '-x', str(UF2)], check=True, timeout=60)
    if not wait_for(lambda: not in_bootloader(), 30):
        raise SystemExit(f'{label} didn\'t restart after flashing')
    print(f'{label}: flashed')


def flash():
    # Usually only the plugged-in half needs flashing: the other one just reports its keys. So flash every half that
    # answers over USB, then give a few seconds for another half to turn up in its bootloader (plug it in and
    # double-tap RESET) before finishing.
    halves = running_halves()
    for n, path in enumerate(halves, 1):
        print(f'Half {n}: sending it to its bootloader')
        send_to_bootloader(path)
        if not wait_for(in_bootloader, 15):
            raise SystemExit(f'Half {n} didn\'t show up in its bootloader')
        load(f'Half {n}')
    if not halves:
        print('No half answering over USB: double-tap RESET on the half to flash')
        if not wait_for(in_bootloader, 60):
            raise SystemExit('No half showed up in its bootloader')
        load('Half 1')
    print(f'To flash the other half too: plug it in and double-tap its RESET within {SECOND_HALF_WAIT} s')
    if wait_for(in_bootloader, SECOND_HALF_WAIT):
        load('Other half')
    else:
        print('Done')


def main():
    build('--compiledb' in sys.argv)
    draw_keymap()
    if '--no-flash' not in sys.argv:
        flash()


if __name__ == '__main__':
    main()
