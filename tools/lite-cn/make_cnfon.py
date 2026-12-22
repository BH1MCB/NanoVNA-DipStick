#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Build DIPSTICK/CN.FON from cn_strings.csv and an OFL Chinese TTF.

Usage:
    python tools/make_cnfon.py cn_strings.csv <font.ttf> CN.FON

Fixed layout (little endian), must match vna_modules/dtl_cn.h:
    0x0000  header 16B: 'CNF2', u32 version, u32 flags, u32 reserved
    0x0010  hash table 1024 * u32      (linear probing; values are file offsets)
    0x1010  codepoint map 65536 * u16  (BMP, 0 = missing, else glyph+1)
    0x21010 translation slots 1024 * 100B: u32 hash, u16 len, <=94B UTF-8, padding
    0x3A010 small glyphs: 72B each, 12x12 4bpp (for size 1 / smallb)
    0x43010 big glyphs:   200B each, 20x20 4bpp (for size 2-4 / big)
    Both sets are row-major, 2 pixels/byte, high nibble first; 512 slots each.

Only strings whose "chinese" column is filled are included.
"""
import csv
import struct
import sys
from PIL import Image, ImageDraw, ImageFont

HASH_OFF = 0x10
HASH_N = 1024
CP_OFF = HASH_OFF + HASH_N * 4          # 0x1010
CP_FIRST = 0
CP_N = 0x10000
TRANS_OFF = CP_OFF + CP_N * 2          # 0x21010
TRANS_SLOT = 100
GLYPH_OFF = TRANS_OFF + HASH_N * TRANS_SLOT  # 0x3A010, small set
GLYPH_BIG_OFF = GLYPH_OFF + 512 * 72          # 0x43010, big set
GLYPH_SLOTS = 512
GW, GH = 12, 12
BIG_W, BIG_H = 20, 20
GLYPH_BYTES = (GW * GH + 1) // 2
BIG_BYTES = (BIG_W * BIG_H + 1) // 2
FNV_BASIS = 2166136261
FNV_PRIME = 16777619


def c_unescape(s: str) -> str:
    out = bytearray()
    i = 0
    while i < len(s):
        if s[i] == '\\' and i + 1 < len(s):
            c = s[i + 1]
            out.append({'n': 10, 't': 9, 'r': 13, '0': 0}.get(c, ord(c)))
            i += 2
        else:
            out.extend(s[i].encode('utf-8'))
            i += 1
    return out.decode('utf-8')


def fnv1a(s: str) -> int:
    h = FNV_BASIS
    for b in s.encode('utf-8'):
        h = ((h ^ b) * FNV_PRIME) & 0xFFFFFFFF
    return h


def render_glyph(font, ch: str, w: int, h: int, baseline: int) -> bytes:
    img = Image.new('L', (w, h), 0)
    d = ImageDraw.Draw(img)
    asc = font.getmetrics()[0]
    d.text((0, asc - baseline), ch, font=font, fill=255)
    px = img.load()
    nib = [min(15, px[x, y] * 15 // 255) for y in range(h) for x in range(w)]
    out = bytearray()
    for i in range(0, len(nib), 2):
        out.append((nib[i] << 4) | (nib[i + 1] if i + 1 < len(nib) else 0))
    return bytes(out)


def main():
    csv_path, ttf_path, out_path = sys.argv[1:4]
    font_small = ImageFont.truetype(ttf_path, 12)
    font_big = ImageFont.truetype(ttf_path, 20)

    rows = list(csv.DictReader(open(csv_path, encoding='utf-8-sig')))
    trans = []
    for r in rows:
        zh = r.get('chinese', '').strip()
        if not zh:
            continue
        en = c_unescape(r['english'])
        zh = c_unescape(zh)
        if zh.encode('utf-8') == en.encode('utf-8'):
            continue                       # unchanged: no need for a slot
        trans.append((en, zh))
    chars = sorted({c for _, zh in trans for c in zh if ord(c) >= 0x80})

    if len(chars) > GLYPH_SLOTS:
        raise SystemExit(f'too many glyphs ({len(chars)} > {GLYPH_SLOTS})')
    cp_index = {}
    glyphs = bytearray()
    glyphs_big = bytearray()
    for i, ch in enumerate(chars):
        cp = ord(ch)
        if not CP_FIRST <= cp < CP_FIRST + CP_N:
            raise SystemExit(f'unsupported glyph: U+{cp:04X}')
        cp_index[cp] = i + 1
        small = render_glyph(font_small, ch, GW, GH, 11)
        big = render_glyph(font_big, ch, BIG_W, BIG_H, 18)
        if not any(small) or not any(big):
            raise SystemExit(f'empty glyph: U+{cp:04X} ({ch})')
        glyphs += small
        glyphs_big += big

    img = bytearray(GLYPH_BIG_OFF + GLYPH_SLOTS * BIG_BYTES)
    img[0:4] = b'CNF2'
    struct.pack_into('<III', img, 4, 2, 0, 0)

    slots = [None] * HASH_N
    hashes = {}
    for en, zh in trans:
        h = fnv1a(en)
        if h in hashes:
            raise SystemExit(f'duplicate key or full hash collision: {hashes[h]!r} and {en!r}')
        hashes[h] = en
        slot = h & (HASH_N - 1)
        occupied = 0
        while slots[slot] is not None:
            slot = (slot + 1) & (HASH_N - 1)
            occupied += 1
            if occupied >= HASH_N:
                raise SystemExit('translation table full')
        data = zh.encode('utf-8')
        if len(data) > 94:
            raise SystemExit(f'translation too long (>94B): {zh}')
        slots[slot] = (h, data)
        struct.pack_into('<I', img, HASH_OFF + slot * 4, TRANS_OFF + slot * TRANS_SLOT)

    for slot, item in enumerate(slots):
        if item is None:
            continue
        h, data = item
        o = TRANS_OFF + slot * TRANS_SLOT
        struct.pack_into('<IH', img, o, h, len(data))
        img[o + 6:o + 6 + len(data)] = data

    for cp, idx in cp_index.items():
        struct.pack_into('<H', img, CP_OFF + (cp - CP_FIRST) * 2, idx)

    img[GLYPH_OFF:GLYPH_OFF + len(glyphs)] = glyphs
    img[GLYPH_BIG_OFF:GLYPH_BIG_OFF + len(glyphs_big)] = glyphs_big
    open(out_path, 'wb').write(img)
    print(f'{len(trans)} translations, {len(chars)} glyphs x2, {len(img)} bytes -> {out_path}')


if __name__ == '__main__':
    main()
