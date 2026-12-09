#!/usr/bin/env python3
"""Compare two ares CPU traces (tools/xtrace.js) of builds whose code may sit at
different addresses. Addresses in the second build are mapped onto the first via
shared function symbols, then it prints the code each build ran that the other
never did, earliest frame first. The first lines are where behaviour diverges.

  python3 tools/xtrace_diff.py GOOD.elf GOOD.xtrace BAD.elf BAD.xtrace [-n 15]
"""
import argparse, bisect, mmap, struct, subprocess

def text_syms(elf):
    d = {}
    for l in subprocess.run(['mips-linux-gnu-nm', elf], capture_output=True, text=True).stdout.splitlines():
        p = l.split()
        if len(p) == 3 and p[1] in 'Tt' and not p[2].startswith('.L'):
            d.setdefault(p[2], int(p[0], 16))
    return d

def coverage(path, conv, lo=0x80000400):
    f = open(path, 'rb'); m = mmap.mmap(f.fileno(), 0, access=mmap.ACCESS_READ)
    first, frame = {}, 0
    for off in range(2080, len(m) - 11, 12):
        a, b, tc = struct.unpack_from('<III', m, off)
        t = tc >> 28
        if t == 1: frame = a; continue
        if t or a < lo: continue  # skip boot polling loops near 0x80000100
        for p in range(a, b, 4):
            first.setdefault(conv(p), frame)
    return first

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('good_elf'); ap.add_argument('good_trace')
    ap.add_argument('bad_elf'); ap.add_argument('bad_trace')
    ap.add_argument('-n', type=int, default=15)
    a = ap.parse_args()
    gs, bs = text_syms(a.good_elf), text_syms(a.bad_elf)
    pairs = sorted((bs[n], gs[n]) for n in gs if n in bs)
    keys = [p[0] for p in pairs]
    def b2g(x):
        i = bisect.bisect_right(keys, x) - 1
        return x - pairs[i][0] + pairs[i][1] if i >= 0 else x
    G = coverage(a.good_trace, lambda x: x)
    B = coverage(a.bad_trace, b2g)
    names = sorted((v, k) for k, v in gs.items())
    addrs = [v for v, _ in names]
    def name(x):
        i = bisect.bisect_right(addrs, x) - 1
        return f'{names[i][1]}+0x{x - addrs[i]:X}' if i >= 0 else hex(x)
    for label, A, Bx in (('only in good', G, B), ('only in bad', B, G)):
        print(label + ' (frame, code):')
        for fr, x in sorted((f, x) for x, f in A.items() if x not in Bx)[:a.n]:
            print(f'  {fr:5d} {name(x)}')

if __name__ == '__main__':
    main()
