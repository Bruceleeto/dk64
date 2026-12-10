#!/usr/bin/env python3
"""Port progress: like progress_read.py, but a function counts as done once it
has C, matching or not.

A function is still to do if its `#pragma GLOBAL_ASM` is not covered by C,
i.e. it is not inside an `#ifndef NONMATCHING ... #else <C> #endif` block
(or `#if !defined(NONMATCHING) || defined(NMOFF_x)`, the per-function form).
Function sizes come from progress/progress.*.csv (written by the matching
build), code totals from decompressed.us.yaml, the same as the official count.
Handwritten asm (hasm) is outside both counts, so it is listed separately: the
.s files in src/, and functions whose GLOBAL_ASM points into hasm/ (checked-in
asm, not extracted from the ROM).

Usage: tools/port_progress.py [-v]   (-v lists the remaining functions)
"""
import csv
import glob
import os
import re
import sys

import yaml

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OVERLAYS = ['dk64_boot', 'global_asm', 'menu', 'multiplayer', 'minecart',
            'bonus', 'race', 'critter', 'arcade', 'jetpac', 'boss']
ROM_END = 0x21DE360

PRAGMA = re.compile(r'#pragma\s+GLOBAL_ASM\(\s*"([^"]+)"')
DIRECTIVE = re.compile(r'\s*#\s*(ifndef|ifdef|if|elif|else|endif)\b\s*(\S*)')


def code_bytes():
    """Bytes of C segments per overlay (same rule as tools/progress_read.py)."""
    with open(os.path.join(ROOT, 'decompressed.us.yaml')) as f:
        segs = yaml.safe_load(f)['segments']
    totals = {}
    for i, seg in enumerate(segs):
        if not isinstance(seg, dict) or seg.get('name') not in OVERLAYS:
            continue
        subs = seg.get('subsegments', [])
        for j, sub in enumerate(subs):
            if j + 1 < len(subs):
                nxt = subs[j + 1]
            elif i + 1 < len(segs):
                nxt = segs[i + 1]
            else:
                nxt = None
            end = ROM_END if nxt is None else (nxt['start'] if isinstance(nxt, dict) else nxt[0])
            start = sub['start'] if isinstance(sub, dict) else sub[0]
            kind = sub.get('type') if isinstance(sub, dict) else sub[1]
            if kind == 'c':
                totals[seg['name']] = totals.get(seg['name'], 0) + end - start
    return totals


def asm_only_functions():
    """Names of functions whose only body is a GLOBAL_ASM pragma."""
    todo = set()
    for path in glob.glob(os.path.join(ROOT, 'src', '**', '*.c'), recursive=True):
        # Stack of (is_ifndef_nonmatching, in_else_branch, has_else)
        stack = []
        pending = []  # pragmas inside the current #ifndef NONMATCHING branch
        with open(path, errors='replace') as f:
            for line in f:
                m = DIRECTIVE.match(line)
                if m:
                    kind, arg = m.groups()
                    if kind in ('ifndef', 'ifdef', 'if'):
                        stack.append([(kind == 'ifndef' and arg == 'NONMATCHING')
                                      or (kind == 'if' and arg.startswith('!defined(NONMATCHING)')),
                                      False, pending])
                        pending = []
                    elif kind == 'else' and stack:
                        stack[-1][1] = True
                    elif kind == 'endif' and stack:
                        nm, has_else, outer = stack.pop()
                        if not (nm and has_else):
                            todo.update(pending)  # no C alternative
                        pending = outer
                    continue
                m = PRAGMA.search(line)
                if m and m.group(1).startswith('hasm/'):
                    continue  # checked-in handwritten asm: counted with hasm_files()
                if m:
                    name = os.path.splitext(os.path.basename(m.group(1)))[0]
                    if stack and stack[-1][0] and not stack[-1][1]:
                        pending.append(name)
                    else:
                        todo.add(name)
        todo.update(pending)
    return todo


def hasm_files():
    out = []
    for path in sorted(glob.glob(os.path.join(ROOT, 'src', '**', '*.s'), recursive=True) +
                       glob.glob(os.path.join(ROOT, 'hasm', '**', '*.s'), recursive=True)):
        with open(path, errors='replace') as f:
            insns = sum(1 for l in f if re.match(r'\s*/\* [0-9A-F]+ [0-9A-F]+ [0-9A-F]{8} \*/', l))
        out.append((os.path.relpath(path, ROOT), insns * 4))
    return out


def main():
    verbose = '-v' in sys.argv
    totals = code_bytes()
    todo = asm_only_functions()

    rows = {}
    for ov in OVERLAYS:
        with open(os.path.join(ROOT, 'progress', f'progress.{ov}.csv')) as f:
            for r in csv.DictReader(f):
                rows[r['function']] = (ov, int(r['length']))

    left = {ov: [0, 0] for ov in OVERLAYS}
    remaining = []
    for name in todo:
        if name in rows:
            ov, size = rows[name]
            left[ov][0] += 1
            left[ov][1] += size
            remaining.append((size, ov, name))

    print('Port progress (C, matching or not):')
    all_total = all_left = 0
    for ov in OVERLAYS:
        total = totals.get(ov, 0)
        n, b = left[ov]
        all_total += total
        all_left += b
        pct = 100 * (total - b) / total if total else 100
        print(f'  {ov:12} {pct:8.4f}%  {n:4} functions / {b:7} bytes left')
    print(f'  {"total":12} {100 * (all_total - all_left) / all_total:8.4f}%  '
          f'{sum(v[0] for v in left.values()):4} functions / {all_left:7} bytes left')

    hasm = hasm_files()
    print(f'Handwritten asm still to rewrite: {len(hasm)} files, ~{sum(b for _, b in hasm)} bytes')
    if verbose:
        for path, b in hasm:
            print(f'    {path} ({b} bytes)')
        print('Remaining functions:')
        for size, ov, name in sorted(remaining, reverse=True):
            print(f'    {size:6}  {ov:12} {name}')


if __name__ == '__main__':
    main()
