#!/usr/bin/env python3
"""Rebuilds the cheat-sheet PDFs from keymap.c.

Exports the layers into keymap-data.js, which the HTML pages draw their key grids from, then prints each page to PDF
with headless Chrome. Run it after changing keymap.c or a page.
"""
import json
import re
import subprocess
from pathlib import Path

HERE = Path(__file__).resolve().parent
PAGES = ['cheatsheet', 'cheatsheet-miryoku']
CHROME = '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome'


def export_keymap():
    keymap_c = HERE / 'keymap.c'
    source = keymap_c.read_text()
    # c2json's preprocessor mode fails on this keymap, so names like CTL_A come through as written; the #defines
    # map them to what they stand for, and cheatsheet.js follows them.
    result = subprocess.run(
        ['qmk', 'c2json', '--no-cpp', '-kb', 'sofle_choc', '-km', 'kedvall', str(keymap_c)],
        capture_output=True, text=True, check=True,
    )
    layers = json.loads(result.stdout)['layers']
    enum = re.search(r'enum layers\s*\{(.*?)\}', source, re.S).group(1)
    names = re.findall(r'^\s*(_\w+)', enum, re.M)
    if len(names) != len(layers):
        raise SystemExit(f'{len(names)} layer names in the enum but {len(layers)} layers in keymaps[]')
    defines = dict(re.findall(r'^#define\s+(\w+)\s+(\S.*?)\s*(?://.*)?$', source, re.M))
    data = {'layers': dict(zip(names, layers)), 'aliases': defines}
    (HERE / 'keymap-data.js').write_text(
        '// Written by build_cheatsheets.py from keymap.c\nconst KEYMAP = ' + json.dumps(data) + ';\n'
    )


def print_pdfs():
    for page in PAGES:
        pdf = HERE / f'{page}.pdf'
        subprocess.run(
            [CHROME, '--headless', '--no-pdf-header-footer', '--virtual-time-budget=4000', f'--print-to-pdf={pdf}',
             (HERE / f'{page}.html').as_uri()],
            capture_output=True, check=True,
        )
        pages = len(re.findall(rb'/Type\s*/Page[^s]', pdf.read_bytes()))
        print(f'{pdf.name}: {pages} page{"s" if pages != 1 else ""}')


if __name__ == '__main__':
    export_keymap()
    print_pdfs()
