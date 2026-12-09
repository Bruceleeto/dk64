#!/usr/bin/env python3
"""Recalculate the N64 header checksum (CIC-NUS-6105, as used by DK64).

The boot code checksums ROM 0x1000-0x101000 and halts if it doesn't match the
header words at 0x10/0x14, so any non-matching build must be fixed up.

Usage: tools/n64crc.py ROM [--check]
"""
import struct
import sys

START, LENGTH = 0x1000, 0x100000
SEED_6105 = 0xDF26F436
M = 0xFFFFFFFF


def rol(v, n):
    return ((v << n) | (v >> (32 - n))) & M if n else v


def crc_6105(rom):
    t1 = t2 = t3 = t4 = t5 = t6 = SEED_6105
    words = struct.unpack_from('>%dI' % (LENGTH // 4), rom, START)
    for k, d in enumerate(words):
        i = START + k * 4
        if (t6 + d) & M < t6:
            t4 = (t4 + 1) & M
        t6 = (t6 + d) & M
        t3 ^= d
        r = rol(d, d & 0x1F)
        t5 = (t5 + r) & M
        if t2 > d:
            t2 ^= r
        else:
            t2 ^= t6 ^ d
        j = 0x40 + 0x0710 + (i & 0xFF)
        t1 = (t1 + (struct.unpack_from('>I', rom, j)[0] ^ d)) & M
    return t6 ^ t4 ^ t3, t5 ^ t2 ^ t1


def main():
    path = sys.argv[1]
    with open(path, 'rb') as f:
        rom = bytearray(f.read())
    crc = crc_6105(rom)
    old = struct.unpack_from('>II', rom, 0x10)
    if '--check' in sys.argv:
        print(f'header {old[0]:08X} {old[1]:08X}  computed {crc[0]:08X} {crc[1]:08X}  '
              f'{"OK" if old == crc else "MISMATCH"}')
        sys.exit(0 if old == crc else 1)
    if old != crc:
        struct.pack_into('>II', rom, 0x10, *crc)
        with open(path, 'wb') as f:
            f.write(rom)
        print(f'{path}: checksum fixed {old[0]:08X} {old[1]:08X} -> {crc[0]:08X} {crc[1]:08X}')


if __name__ == '__main__':
    main()
