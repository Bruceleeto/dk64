#!/usr/bin/env python3
"""Asset pack for the native ports (Linux, Dreamcast), made from the user's ROM at build time.

The game finds assets through 32 pointer tables at ROM 0x101C50; some tables are gzip-compressed.
The pack holds every table file already unpacked, so the game neither reads the ROM nor inflates
anything at runtime (DKR's port does the same with its assets.bin). The ROM ranges the game still
reads raw (the table directories, audio, a few anti-tamper words in the boot area) go in as they are.

Layout (little-endian):
  0x00  'DKPK', version, file-index offset, raw-index offset
  file index: 32 x (count, offset of that table's entries); entry = (pack offset, size); size 0 = none
  raw index:  count, then (rom start, rom end, pack offset), sorted, not overlapping
  data, each blob 16-aligned

usage: pc_pack.py ROM OUT
"""
import struct
import sys
import zlib

BASE = 0x101C50  # gOverlayTable[11].rom_code_start: the pointer-table directory
# D_global_asm_80748E18: tables whose files are gzip-compressed
COMPRESSED = [1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 1, 0, 1, 1, 1, 0,
              1, 1, 1, 1, 0, 0, 1, 0, 1, 1, 0, 0, 0, 0, 0, 0]
VERSION = 1


def be32(b, o):
    return struct.unpack_from('>I', b, o)[0]


def tables(rom):
    """[(table, [entry words])]; each table's entry count comes from its first entry, as 8066B5F4 does."""
    out = []
    for t in range(32):
        o = be32(rom, BASE + 4 * t)
        n = ((be32(rom, BASE + o) & 0x7FFFFFFF) - o) // 4
        out.append([be32(rom, BASE + o + 4 * k) for k in range(n)])
    return out


def resolve(rom, ent, i, depth=0):
    """(rom start, rom end) of file i, following redirects (8066B4D4)."""
    if depth > 16:
        raise ValueError('redirect loop')
    off = ent[i]
    if off & 0x80000000:
        j = struct.unpack_from('>h', rom, BASE + (off & 0x7FFFFFFF))[0]
        return resolve(rom, ent, j, depth + 1)
    return BASE + off, BASE + (ent[i + 1] & 0x7FFFFFFF)


def inflate(blob):
    if blob[:2] == b'\x1f\x8b':
        return zlib.decompress(blob, 31)
    return zlib.decompress(blob, -15)


def main():
    rom = open(sys.argv[1], 'rb').read()
    tabs = tables(rom)
    sizes26 = {}  # table 26: each compressed table's unpacked sizes (u32 per file)
    for t in range(32):
        if COMPRESSED[t]:
            a, b = resolve(rom, tabs[26], t)
            sizes26[t] = struct.unpack('>%dI' % ((b - a) // 4), rom[a:b])
    data = bytearray()
    blobs = {}  # bytes -> pack offset (redirects and duplicates share one copy)

    def add(b):
        b = bytes(b)
        if b not in blobs:
            while len(data) % 16:
                data.append(0)
            blobs[b] = len(data)
            data.extend(b)
        return blobs[b]

    index = []
    lastEnd = 0
    for t, ent in enumerate(tabs):
        rows = []
        for i in range(len(ent) - 1):
            a, b = resolve(rom, ent, i)
            lastEnd = max(lastEnd, b)
            if b <= a:
                rows.append((0, 0))
                continue
            blob = rom[a:b]
            if COMPRESSED[t]:
                try:
                    blob = inflate(blob)
                except zlib.error:
                    rows.append((0, 0))  # not a file the game can unpack either
                    continue
                # the game's buffer (and the size its swapper gets) is table 26's size, a byte over for
                # some odd lengths: pad to it, so pc_packswap swaps exactly what the game would
                want = sizes26[t][i] if i < len(sizes26[t]) else len(blob)
                if want > len(blob):
                    blob += bytes(want - len(blob))
            rows.append((add(blob), len(blob)))
        index.append(rows)

    # read raw: the boot area's anti-tamper words, the directory and tables, the redirect headers
    # (inside the asset area: 8066B4D4 reads 8 bytes there), and everything past the last file (audio)
    raw = [(0, 0x1000), (0x101A40, BASE + 0x80)]
    for t, ent in enumerate(tabs):
        o = be32(rom, BASE + 4 * t)
        raw.append((BASE + o, BASE + o + 4 * len(ent)))
        for w in ent:
            if w & 0x80000000:
                h = BASE + (w & 0x7FFFFFFF)
                raw.append((h, h + 8))
    raw.append((lastEnd, len(rom)))
    raw.sort()
    merged = []
    for a, b in raw:
        if merged and a <= merged[-1][1]:
            merged[-1] = (merged[-1][0], max(merged[-1][1], b))
        else:
            merged.append((a, b))
    rawRows = [(a, b, add(rom[a:b])) for a, b in merged]
    # files of uncompressed tables are also read by ROM address (collision cells stream that way): their
    # copy in the pack is the ROM's bytes, so point at it
    for t, ent in enumerate(tabs):
        if COMPRESSED[t]:
            continue
        for i in range(len(ent) - 1):
            if ent[i] & 0x80000000:
                continue
            a, b = BASE + ent[i], BASE + (ent[i + 1] & 0x7FFFFFFF)
            if b > a and not any(x < b and a < y for x, y, _ in rawRows):
                rawRows.append((a, b, blobs[bytes(rom[a:b])]))
    rawRows.sort()

    head = 16
    fileIdx = head
    entriesAt = fileIdx + 32 * 8
    nEntries = sum(len(r) for r in index)
    rawIdx = entriesAt + nEntries * 8
    dataAt = (rawIdx + 4 + len(rawRows) * 12 + 15) & ~15
    out = bytearray(struct.pack('<4sIII', b'DKPK', VERSION, fileIdx, rawIdx))
    pos = entriesAt
    for rows in index:
        out += struct.pack('<II', len(rows), pos)
        pos += len(rows) * 8
    for rows in index:
        for off, size in rows:
            out += struct.pack('<II', off + dataAt if size else 0, size)
    out += struct.pack('<I', len(rawRows))
    for a, b, off in rawRows:
        out += struct.pack('<III', a, b, off + dataAt)
    out += b'\0' * (dataAt - len(out))
    out += data
    open(sys.argv[2], 'wb').write(out)
    print('pc_pack: %d files, %d raw ranges (%d KB), %.1f MB' %
          (nEntries, len(rawRows), sum(b - a for a, b, _ in rawRows) // 1024, len(out) / 1048576))


# The overlays as they load (tools/build_rom.py's order: gzip(code) + gzip(data) each, padded to 0x10):
# tools/pc_texwalk.c reads the game's texture tables from them. 'DKOV', count, then per overlay
# (vram, size, offset) and the images.
OVERLAY_VRAM = [0x805FB300] + [0x80024000] * 9


def overlays(rom, out):
    import zlib
    pos, images = 0x113F0, []
    for vram in OVERLAY_VRAM:
        img = b''
        for _ in range(2):
            while rom[pos:pos + 2] != b'\x1f\x8b':
                pos += 1
            d = zlib.decompressobj(31)
            img += d.decompress(rom[pos:])
            pos = len(rom) - len(d.unused_data)
        images.append((vram, img))
    head = b'DKOV' + struct.pack('<I', len(images))
    at = len(head) + 12 * len(images)
    body = b''
    for vram, img in images:
        head += struct.pack('<III', vram, len(img), at + len(body))
        body += img + b'\0' * (-len(img) % 16)
    open(out, 'wb').write(head + body)


if __name__ == '__main__':
    if sys.argv[1] == '--overlays':
        overlays(open(sys.argv[2], 'rb').read(), sys.argv[3])
    else:
        main()
