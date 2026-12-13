#!/usr/bin/env python3
"""Where the Dreamcast build's time goes: reads pc/prof_samples.bin (DC_PROF=1, dreamcast/port_gfx.c) and the ELF,
and prints the functions with the most samples."""
import struct, subprocess, sys, bisect, os

elf = sys.argv[1] if len(sys.argv) > 1 else 'dk64.elf'
path = sys.argv[2] if len(sys.argv) > 2 else 'pc/prof_samples.bin'
nm = os.path.join(os.environ.get('KOS_CC_BASE', '/opt/toolchains/dc/sh-elf'), 'bin', 'sh-elf-nm')
data = open(path, 'rb').read()
total, outside, size, base = struct.unpack_from('<4I', data)
counts = struct.unpack_from('<%dH' % ((len(data) - 16) // 2), data, 16)
syms = []
for line in subprocess.run([nm, '-n', elf], capture_output=True, text=True).stdout.splitlines():
    parts = line.split()
    if len(parts) == 3 and parts[1] in 'tTwW':
        syms.append((int(parts[0], 16), parts[2]))
addrs = [a for a, _ in syms]
per = {}
for i, c in enumerate(counts):
    if c:
        j = bisect.bisect_right(addrs, base + i * size) - 1
        name = syms[j][1] if j >= 0 else '?'
        per[name] = per.get(name, 0) + c
print('%d samples, %d outside the code' % (total, outside))
for name, c in sorted(per.items(), key=lambda x: -x[1])[:int(sys.argv[3]) if len(sys.argv) > 3 else 60]:
    print('%6.2f%% %6d  %s' % (100.0 * c / max(total, 1), c, name))
