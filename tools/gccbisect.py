#!/usr/bin/env python3
"""Find the C file whose gcc build breaks the game.

Builds every object twice, with IDO (NON_MATCHING=1) and with gcc (COMPILER=gcc),
then links mixes: gcc for some files, IDO for the rest, and bisects on boot
(tools/boottest.py: object_timer must advance). IDO and gcc objects link together.

Files that host handwritten asm (#pragma GLOBAL_ASM("hasm/...")) carry that asm
inline in their IDO objects; when such a file is on IDO, its separately assembled
hasm objects are swapped for empty ones. Mixed builds put libgcc in global_asm
(LIBGCC_SEG), since IDO boot objects plus libgcc overflow the boot slot.

Usage: tools/gccbisect.py [--rebuild] [--seconds N]
Rerun after each fix (one culprit per run). Leaves a gcc build in build/us.
"""
import argparse
import glob
import os
import re
import shutil
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CACHE = os.path.join(ROOT, 'build', 'gccbisect')
BUILD = os.path.join(ROOT, 'build', 'us')
JOBS = str(os.cpu_count() or 4)


PLAY = False
ARES_TEST = os.environ.get('ARES_TEST', 'ares-test')  # the ares fork's headless test runner

def sh(cmd, **kw):
    return subprocess.run(cmd, cwd=ROOT, shell=isinstance(cmd, str), capture_output=True, text=True, **kw)


def objects():
    objs = glob.glob(os.path.join(BUILD, 'src', '**', '*.c.o'), recursive=True) + \
        glob.glob(os.path.join(BUILD, 'imported', '**', '*.o'), recursive=True)
    return sorted(os.path.relpath(o, BUILD) for o in objs)


def hasm_hosts():
    """{host object: [hasm .s paths]}"""
    out = {}
    for c in glob.glob(os.path.join(ROOT, 'src', '**', '*.c'), recursive=True):
        hs = re.findall(r'^#pragma GLOBAL_ASM\("(hasm/[^"]+)"\)', open(c, errors='replace').read(), re.M)
        if hs:
            out[os.path.relpath(c, ROOT) + '.o'] = hs
    return out


def relink(env=None):
    for f in ('donkeykong64.us.imported.ld', 'imported_syms.ld'):
        if os.path.exists(os.path.join(BUILD, f)):
            os.remove(os.path.join(BUILD, f))
    return sh(['make', '-j' + JOBS, 'COMPILER=gcc'], env=env)


def build(kind):
    args = ['make', '-j' + JOBS] + (['COMPILER=gcc'] if kind == 'gcc' else ['NON_MATCHING=1'])
    r = sh(args)
    if r.returncode:
        sys.exit(f'{kind} build failed:\n{r.stdout[-3000:]}{r.stderr[-3000:]}')
    dst = os.path.join(CACHE, kind)
    shutil.rmtree(dst, ignore_errors=True)
    for o in objects():
        os.makedirs(os.path.dirname(os.path.join(dst, o)), exist_ok=True)
        shutil.copy2(os.path.join(BUILD, o), os.path.join(dst, o))


def boots(gcc_set, all_objs, seconds):
    """Link gcc objects for gcc_set, IDO for the rest; does it boot?"""
    # The compiler flag file first: if make made it after the copies, it would
    # be newer than them and every object would be recompiled with gcc.
    sh(['make', 'COMPILER=gcc', 'build/us/nonmatching.1.gcc'])
    for o in all_objs:
        src = os.path.join(CACHE, 'gcc' if o in gcc_set else 'ido', o)
        if not os.path.exists(src):  # only one compiler made it (e.g. a gcc-only file)
            src = os.path.join(CACHE, 'gcc', o)
        shutil.copy(src, os.path.join(BUILD, o))  # copy, not copy2: newer than its sources
    shutil.rmtree(os.path.join(BUILD, 'hasm'), ignore_errors=True)
    empty = os.path.join(CACHE, 'empty.o')
    if not os.path.exists(empty):
        sh(f'echo | mips-linux-gnu-as -EB -march=vr4300 -mabi=32 -o {empty} -')
    for host, hs in hasm_hosts().items():
        if host not in gcc_set:
            for h in hs:
                os.makedirs(os.path.dirname(os.path.join(BUILD, h + '.o')), exist_ok=True)
                shutil.copy(empty, os.path.join(BUILD, h + '.o'))
    # libgcc in global_asm (also always resident): IDO boot objects plus libgcc
    # would not fit the boot segment's ROM slot.
    r = relink(dict(os.environ, LIBGCC_SEG='global_asm'))
    if r.returncode:
        sys.exit(f'mixed link failed:\n{r.stdout[-3000:]}{r.stderr[-3000:]}')
    if PLAY:  # no faulted (STOPPED) thread after scripted play into a new game
        aq = '0x' + next(l.split()[0] for l in sh(['mips-linux-gnu-nm', 'build/us/donkeykong64.us.elf']).stdout.splitlines()
                         if l.endswith(' __osActiveQueue'))
        r = sh([ARES_TEST, 'tools/playtest.js', 'build/us/donkeykong64.us.z64', str(seconds), aq, '--timeout', '1200'])
        states = re.findall(r'^THREAD \S+ id \d+ state (\d+)', r.stdout, re.M)
        return bool(states) and '1' not in states
    r = sh([sys.executable, 'tools/boottest.py', '--seconds', str(seconds), '--step', str(max(1, seconds // 3))])
    # Must reach the menu and keep running there: object_timer still moving
    # between the last two samples (it resets on a map change).
    rows = re.findall(r'object_timer=(0x[0-9a-f]+) current_map=(0x[0-9a-f]+)', r.stdout)
    return len(rows) >= 2 and rows[-1][1] == '0x4c' and rows[-1] != rows[-2]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--rebuild', action='store_true', help='rebuild both object caches')
    ap.add_argument('--seconds', type=int, default=40)
    ap.add_argument('--play', action='store_true', help='pass = no crashed thread after scripted play (tools/playtest.js)')
    args = ap.parse_args()
    global PLAY
    PLAY = args.play

    if args.rebuild or not os.path.isdir(os.path.join(CACHE, 'gcc')):
        print('building with IDO (NON_MATCHING=1)...', flush=True)
        build('ido')
        print('building with gcc...', flush=True)
        build('gcc')
    all_objs = sorted(set(os.path.relpath(p, os.path.join(CACHE, 'gcc'))
                          for p in glob.glob(os.path.join(CACHE, 'gcc', '**', '*.o'), recursive=True)))
    fixed = {o for o in all_objs if not os.path.exists(os.path.join(CACHE, 'ido', o))} | \
        {o for o in all_objs if o.startswith('src/dk64_boot/')}
    # dk64_boot is always gcc: ll.c also defines gcc's 64-bit helpers
    # (__divdi3, __fixsfdi, ...), and IDO boot objects with it overflow the slot.
    cands = [o for o in all_objs if o not in fixed]
    print(f'{len(cands)} files to bisect', flush=True)

    if boots(set(all_objs), all_objs, args.seconds):
        print('all-gcc build boots: nothing to find')
        return
    if not boots(fixed, all_objs, args.seconds):
        print('fails with only dk64_boot on gcc: the culprit is in src/dk64_boot')
        return
    # Invariant: gcc for lo+cands[:hi] fails ... find the smallest prefix that fails.
    lo, hi = 0, len(cands)  # cands[:lo] boots, cands[:hi] fails
    while hi - lo > 1:
        mid = (lo + hi) // 2
        ok = boots(set(cands[:mid]) | fixed, all_objs, args.seconds)
        print(f'  gcc for first {mid}/{len(cands)}: {"boots" if ok else "FAILS"}', flush=True)
        if ok:
            lo = mid
        else:
            hi = mid
    culprit = cands[hi - 1]
    print(f'culprit: {culprit} (gcc for it plus the {hi - 1} files before it fails)')
    # leave a plain gcc build behind
    for o in all_objs:
        shutil.copy(os.path.join(CACHE, 'gcc', o), os.path.join(BUILD, o))
    shutil.rmtree(os.path.join(BUILD, 'hasm'), ignore_errors=True)
    relink()


if __name__ == '__main__':
    main()
