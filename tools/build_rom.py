#!/usr/bin/env python3
"""Build a playable ROM: compress our compiled overlays and pack them into the
original ROM layout.

The repo's uncompressed z64 only exists to be byte-compared: it is the original
ROM with decompressed copies of the overlays appended, and the boot loader
still inflates the ORIGINAL compressed overlays. This tool makes a ROM that
runs the code we build:

  * header, boot, entry and dk64_boot come from our build, padded to their
    original slot (0x0 - 0x11320);
  * every other byte (rspText, assets) comes from the base ROM, at its
    original offset, so hard-coded asset offsets stay valid;
  * each overlay is compressed as gzip(code) + gzip(data), padded to 0x10,
    exactly like the original (gzip 1.2.4 -9 -n reproduces it byte for byte).
    Overlays go to their original region if they fit, else after the end of
    the base ROM;
  * in a NON_MATCHING build the boot loader reads overlay ROM bounds from
    gOverlayRomTable, which is patched here with where they actually went.

A matching build must come out identical to the base ROM; this is checked.

Usage: tools/build_rom.py ELF UNCOMPRESSED_Z64 BASEROM OUT_Z64 [--matching]
"""
import os
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
GZIP = os.path.join(ROOT, 'tools', 'gzip-1.2.4', 'gzip')
NM = 'mips-linux-gnu-nm'

# gOverlayTable index -> overlay, in original ROM order
OVERLAYS = [  # (table index, name)
    (1, 'global_asm'), (10, 'menu'), (2, 'multiplayer'), (3, 'minecart'),
    (4, 'bonus'), (5, 'race'), (6, 'critter'), (7, 'boss'), (8, 'arcade'),
    (9, 'jetpac'),
]
BOOT_SLOT_END = 0x11320            # dk64_boot ends here; rspText follows
RSPTEXT = (0x11320, 0x113F0)
OVL_REGION = (0x113F0, 0x101A40)   # original compressed-overlay region
ROM_TABLE_ENTRIES = 12             # 0..10 = gOverlayTable, 11 = rspText
ROM_TABLE_MAGIC = 0xDEAD0000


def symbols(elf):
    out = subprocess.run([NM, elf], capture_output=True, text=True, check=True).stdout
    syms = {}
    for line in out.splitlines():
        parts = line.split()
        if len(parts) == 3:
            syms[parts[2]] = int(parts[0], 16)
    return syms


def gzip_member(raw):
    return subprocess.run([GZIP, '-9', '-c', '-n'], input=raw,
                          capture_output=True, check=True).stdout


def overlay_blob(name, syms, z64):
    """Compressed code member + data member for one overlay, padded to 0x10."""
    vram = syms[f'{name}_VRAM']
    rom = syms[f'{name}_ROM_START']
    end = syms[f'{name}_RODATA_END']
    # global_asm's code member also carries the F3DEX2 microcode data
    split = syms['_binary_bin_global_asm_f3dex2_bin_end'] if name == 'global_asm' \
        else syms[f'{name}_TEXT_END']
    raw = z64[rom:rom + (end - vram)]
    blob = gzip_member(raw[:split - vram]) + gzip_member(raw[split - vram:])
    return blob + b'\0' * (-len(blob) % 0x10)


def n64_crc_fix(rom):
    sys.path.insert(0, os.path.join(ROOT, 'tools'))
    from n64crc import crc_6105
    struct.pack_into('>II', rom, 0x10, *crc_6105(rom))


def main():
    elf, z64_path, base_path, out_path = sys.argv[1:5]
    matching = '--matching' in sys.argv
    syms = symbols(elf)
    z64 = open(z64_path, 'rb').read()
    rom = bytearray(open(base_path, 'rb').read())
    base_len = len(rom)

    # Boot area: our header/boot/entry/dk64_boot, padded to the original slot
    boot_end = syms['dk64_boot_ROM_END']
    if boot_end > BOOT_SLOT_END:
        sys.exit(f'dk64_boot is 0x{boot_end - BOOT_SLOT_END:X} bytes too big for its slot')
    rom[0:BOOT_SLOT_END] = z64[0:boot_end] + b'\0' * (BOOT_SLOT_END - boot_end)

    # Overlays
    blobs = [(idx, name, overlay_blob(name, syms, z64)) for idx, name in OVERLAYS]
    total = sum(len(b) for _, _, b in blobs)
    fits = total <= OVL_REGION[1] - OVL_REGION[0]
    if fits:
        pos = OVL_REGION[0]
        rom[OVL_REGION[0]:OVL_REGION[1]] = b'\0' * (OVL_REGION[1] - OVL_REGION[0])
    else:
        if matching:
            sys.exit('matching build: overlays do not fit their original region')
        pos = base_len
    bounds = {}
    for idx, name, blob in blobs:
        if pos + len(blob) > len(rom):
            rom.extend(b'\0' * (pos + len(blob) - len(rom)))
        rom[pos:pos + len(blob)] = blob
        bounds[idx] = (pos, pos + len(blob))
        pos += len(blob)
    rom.extend(b'\0' * (-len(rom) % 0x1000))

    # Overlay ROM table read by the NON_MATCHING boot loader
    if 'gOverlayRomTable' in syms:
        off = syms['dk64_boot_ROM_START'] + syms['gOverlayRomTable'] - syms['dk64_boot_VRAM']
        if struct.unpack_from('>I', rom, off)[0] != ROM_TABLE_MAGIC:
            sys.exit('gOverlayRomTable not found where expected (magic mismatch)')
        table = {0: (0x1050, BOOT_SLOT_END), 11: RSPTEXT, **bounds}
        for i in range(ROM_TABLE_ENTRIES):
            struct.pack_into('>II', rom, off + i * 8, *table[i])
    elif not fits:
        sys.exit('overlays moved, but this build has no gOverlayRomTable to point the loader at them')

    n64_crc_fix(rom)
    with open(out_path, 'wb') as f:
        f.write(rom)

    where = f'original region (0x{OVL_REGION[1] - OVL_REGION[0] - total:X} bytes spare)' if fits \
        else f'end of ROM at 0x{base_len:X} (0x{total - (OVL_REGION[1] - OVL_REGION[0]):X} bytes over the original region)'
    print(f'{out_path}: overlays 0x{total:X} bytes, in {where}')
    if matching:
        base = open(base_path, 'rb').read()
        if bytes(rom) != base:
            diff = next(i for i in range(min(len(rom), len(base))) if rom[i] != base[i])
            sys.exit(f'matching build differs from {base_path} at 0x{diff:X}')
        print(f'{out_path}: matches {base_path}')


if __name__ == '__main__':
    main()
