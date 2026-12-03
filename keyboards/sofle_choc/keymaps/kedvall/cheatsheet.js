// Draws the key grids on the cheat-sheet pages from keymap-data.js, which build_cheatsheets.py writes from keymap.c.
// Each <div class="kb" data-layer="_NAV"> gets that layer. The page sets SHEET.base, its base layout, and SHEET.tri
// when two held layers together give a third (NUM + NAV = ADJUST).

const OFF = ['', '', 'off'];

const LAYER_NAMES = {
  _QWERTY: 'Qwerty', _COLEMAK: 'Colemak', _MIRYOKU: 'Miryoku', _MSYM: 'SYM', _MNUM: 'NUM', _ADJUST: 'Adjust',
};

// Keymap names that say more than the key they stand for
const ALIASES = {
  VOICE: ['Voice'], HERDR: ['^B', 'herdr'], CHG_PRV: ['Prev', 'change'], CHG_NXT: ['Next', 'change'],
};

const SYMBOLS = {
  KC_GRV: '`', KC_MINS: '-', KC_EQL: '=', KC_LBRC: '[', KC_RBRC: ']', KC_BSLS: '\\', KC_SCLN: ';', KC_QUOT: "'",
  KC_COMM: ',', KC_DOT: '.', KC_SLSH: '/', KC_TILD: '~', KC_EXLM: '!', KC_AT: '@', KC_HASH: '#', KC_DLR: '$',
  KC_PERC: '%', KC_CIRC: '^', KC_AMPR: '&', KC_ASTR: '*', KC_LPRN: '(', KC_RPRN: ')', KC_UNDS: '_', KC_PLUS: '+',
  KC_LCBR: '{', KC_RCBR: '}', KC_PIPE: '|', KC_COLN: ':', KC_DQUO: '"', KC_LABK: '<', KC_RABK: '>', KC_QUES: '?',
};

const NAMED = {
  KC_ESC: ['Esc'], KC_TAB: ['Tab'], KC_ENT: ['Enter'], KC_SPC: ['Space'], KC_BSPC: ['Bspc'], KC_DEL: ['Del'],
  KC_LEFT: ['←', '', 'big'], KC_DOWN: ['↓', '', 'big'], KC_UP: ['↑', '', 'big'], KC_RGHT: ['→', '', 'big'],
  KC_HOME: ['Home'], KC_END: ['End'], KC_PGUP: ['PgUp'], KC_PGDN: ['PgDn'],
  CW_TOGG: ['Caps', 'Word'], QK_BOOT: ['Boot', 'flash', 'warn'],
  RM_TOGG: ['RGB', 'on/off'], RM_NEXT: ['Effect', 'next'], RM_PREV: ['Effect', 'prev'],
  RM_HUEU: ['Hue+'], RM_HUED: ['Hue−'], RM_SATU: ['Sat+'], RM_SATD: ['Sat−'], RM_VALU: ['Bri+'], RM_VALD: ['Bri−'],
  KC_MPRV: ['Prev'], KC_MRWD: ['Prev'], KC_MNXT: ['Next'], KC_MFFD: ['Next'], KC_MPLY: ['Play'], KC_MUTE: ['Mute'],
  KC_VOLD: ['Vol−'], KC_VOLU: ['Vol+'],
};

const MODS = { CTL: 'Ctrl', CTRL: 'Ctrl', SFT: 'Shift', SHIFT: 'Shift', ALT: 'Opt', OPT: 'Opt', GUI: 'Cmd', CMD: 'Cmd' };

const resolve = code => { while (code in KEYMAP.aliases) code = KEYMAP.aliases[code]; return code; };
const layerName = layer => LAYER_NAMES[layer] || layer.replace(/^_/, '');

// A key as [label, small text, classes]; '' = falls through to the base layer.
function label(code) {
  if (code in ALIASES) return ALIASES[code];
  const kc = resolve(code);
  let m;
  if (kc === 'KC_NO') return OFF;
  if (kc === 'KC_TRNS') return '';
  if ((m = kc.match(/^KC_([A-Z0-9])$/))) return [m[1], '', 'big'];
  if (kc in SYMBOLS) return [SYMBOLS[kc], '', 'big'];
  if (kc in NAMED) return NAMED[kc];
  if ((m = kc.match(/^KC_(F\d+)$/))) return [m[1]];
  if ((m = kc.match(/^KC_[LR](CTL|CTRL|SFT|SHIFT|ALT|OPT|GUI|CMD)$/))) return [MODS[m[1]], '', 'mod'];
  if ((m = kc.match(/^[LR](CTL|SFT|ALT|OPT|GUI|CMD)_T\((\w+)\)$/))) {
    const [t, , k] = label(m[2]);
    return [t, MODS[m[1]], k];
  }
  if ((m = kc.match(/^LT\((\w+),\s*(\w+)\)$/))) return [label(m[2])[0], layerName(m[1]), 'layer'];
  if ((m = kc.match(/^MO\((\w+)\)$/))) return [layerName(m[1]), 'hold', 'layer'];
  if ((m = kc.match(/^PDF\((\w+)\)$/))) return [layerName(m[1]), 'base', 'tight'];
  return [code, 'unknown', 'warn']; // not in the tables above yet
}

// A key that falls through on a held layer: the thumb holding this layer is shown held, and on a tri-layer sheet
// the other half of the pair says what holding both gives.
function fallThrough(layer, pos) {
  const base = resolve(KEYMAP.layers[SHEET.base][pos]);
  const m = base.match(/^(MO|LT)\((\w+)(?:,\s*(\w+))?\)$/);
  if (!m) return '';
  const [, kind, target, tap] = m;
  const [a, b, both] = SHEET.tri || [];
  const name = kind === 'LT' ? label(tap)[0] : layerName(target);
  if (target === layer || (layer === both && (target === a || target === b))) return [name, 'held', 'held'];
  if ((layer === a && target === b) || (layer === b && target === a)) return [layerName(both), '', 'layer'];
  return '';
}

// Position in the keymap's LAYOUT() list: 12 keys per row, after the number row, with the two knob clicks in the
// middle of the bottom row. Thumbs: the inner three of each side.
const keyPos = (r, c) => 12 + r * 12 + (r === 2 && c >= 6 ? 2 : 0) + c;
const THUMBS = [52, 53, 54, 55, 56, 57];

function keySpec(layer, pos, r, c) {
  let spec = label(KEYMAP.layers[layer][pos]);
  if (layer !== SHEET.base) return spec === '' ? fallThrough(layer, pos) : spec;
  if (spec === '' || r === undefined) return spec;
  spec = [...spec];
  const letterBlock = c >= 1 && c <= 10;
  if (r === 1 && letterBlock && c !== 5 && c !== 6) spec[2] = (spec[2] || '') + ' home';
  if (r === 1 && (c === 4 || c === 7)) spec[2] += ' bump'; // the index-finger keys with the homing bump
  if (SHEET.base !== '_QWERTY' && letterBlock) {
    const qwerty = label(KEYMAP.layers._QWERTY[pos])[0];
    if (qwerty !== spec[0]) spec[3] = qwerty; // QWERTY's key in the corner
  }
  return spec;
}

// Column stagger as a fraction of a key: pinky columns sit lowest, middle finger highest.
const stagger = [0.32, 0.32, 0.1, 0, 0.1, 0.16];

function keyEl(spec, col) {
  const el = document.createElement('div');
  const [t, s, k, q] = spec === '' ? ['', '', 'blank'] : spec;
  el.className = 'key ' + (k || '');
  if (q) { const c = document.createElement('span'); c.className = 'q'; c.textContent = q; el.append(c); }
  if (t) el.append(t);
  if (s) { const sm = document.createElement('small'); sm.textContent = s; el.append(sm); }
  const fromCenter = col < 6 ? col : 11 - col;
  el.style.transform = `translateY(calc(var(--u) * ${stagger[fromCenter]}))`;
  return el;
}

for (const kb of document.querySelectorAll('.kb[data-layer]')) {
  const layer = kb.dataset.layer;
  for (let r = 0; r < 3; r++) {
    for (let c = 0; c < 12; c++) {
      const el = keyEl(keySpec(layer, keyPos(r, c), r, c), c);
      el.style.gridRow = r + 1;
      el.style.gridColumn = c < 6 ? c + 1 : c + 2;
      kb.append(el);
    }
  }
  THUMBS.forEach((pos, i) => {
    const el = keyEl(keySpec(layer, pos), i < 3 ? 3 + i : 6 + i);
    el.style.gridRow = 4;
    el.style.gridColumn = i < 3 ? 4 + i : 5 + i;
    el.style.transform = `translateY(calc(var(--u) * 0.42))`;
    kb.append(el);
  });
  kb.style.marginBottom = 'calc(var(--u) * 0.48)';
}
