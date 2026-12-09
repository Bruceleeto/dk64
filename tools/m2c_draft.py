#!/usr/bin/env python3
"""Draft C for functions that only have a GLOBAL_ASM pragma, using m2c.

Each top-level `#pragma GLOBAL_ASM("...")` becomes one of two forms:

  enabled (used by NON_MATCHING builds, switchable with NM_OFF):
      #if !defined(NONMATCHING) || defined(NMOFF_func)
      #pragma GLOBAL_ASM("...")
      #else
      <C>
      #endif

  draft only (C kept for later fixing; every build still uses the asm):
      #if 1 // NMDRAFT func
      ... same ...

Matching builds are unaffected either way.

  python3 tools/m2c_draft.py draft [--min-size N] [--overlay O] [func ...]
      m2c every remaining function (or the ones named) into NMDRAFT blocks.
  python3 tools/m2c_draft.py promote [src/file.c ...]
      Enable every NMDRAFT block in the files, compile them for NON_MATCHING,
      and put back to NMDRAFT each block IDO reports an error in, until the file
      compiles. Prints what stayed a draft.
  python3 tools/m2c_draft.py reset [func ...]
      Put drafts back to bare pragmas (to redraft them).
  python3 tools/m2c_draft.py status
      Count enabled and draft-only blocks.
"""
import argparse, glob, os, re, subprocess, sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..'))
PRAGMA = re.compile(r'^#pragma\s+GLOBAL_ASM\(\s*"([^"]+)"\s*\)\s*$')
DRAFT_IF = '#if 1 // NMDRAFT {}'
ENABLED_IF = '#if !defined(NONMATCHING) || defined(NMOFF_{})'
MARK = '// m2c draft, not yet verified'
OK_MACROS = {'M2C_FIELD', 'M2C_UNK', 'M2C_UNK8', 'M2C_UNK16', 'M2C_UNK32', 'M2C_UNK64', 'M2C_MACROS_H'}
BLOCK_IF = re.compile(r'^#if (?:1 // NMDRAFT (\w+)|!defined\(NONMATCHING\) \|\| defined\(NMOFF_(\w+)\))\s*$')


def run(cmd, **kw):
    return subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True, **kw)


def top_level_pragmas(path):
    """(line index, asm path) of GLOBAL_ASM pragmas not inside any #if."""
    depth, out = 0, []
    for i, line in enumerate(open(path, errors='replace').read().split('\n')):
        s = line.strip()
        if re.match(r'#\s*if', s):
            depth += 1
        elif re.match(r'#\s*endif', s):
            depth -= 1
        elif depth == 0:
            m = PRAGMA.match(s)
            if m:
                out.append((i, m.group(1)))
    return out


def func_size(asm_path):
    n = 0
    for line in open(os.path.join(ROOT, asm_path), errors='replace'):
        if re.match(r'\s*/\* [0-9A-F]+ [0-9A-F]{8} [0-9A-F]{8} \*/', line):
            n += 4
    return n


def m2c(asm_path):
    r = run(['m2c', '--target', 'mips-ido-c', '--context', 'ctx.c', '--globals=used',
             '--deterministic-vars', '--valid-syntax', asm_path], timeout=600)
    if r.returncode or not r.stdout.strip():
        return None, (r.stderr.strip().splitlines() or ['m2c failed'])[-1]
    return r.stdout.rstrip('\n'), None


def cmd_draft(args):
    files = sorted(glob.glob(os.path.join(ROOT, 'src/**/*.c'), recursive=True))
    done = failed = 0
    for path in files:
        rel = os.path.relpath(path, ROOT)
        if args.overlay and f'src/{args.overlay}/' not in rel:
            continue
        pr = top_level_pragmas(path)
        pr = [(i, a) for i, a in pr if '/nonmatchings/' in a]
        if args.funcs:
            pr = [(i, a) for i, a in pr if os.path.basename(a)[:-2] in args.funcs]
        pr = [(i, a) for i, a in pr if func_size(a) >= args.min_size]
        if not pr:
            continue
        r = run([sys.executable, 'tools/m2ctx.py', rel])
        if r.returncode:
            print(f'{rel}: m2ctx failed', file=sys.stderr); continue
        lines = open(path).read().split('\n')
        for i, asm in reversed(pr):  # bottom-up keeps earlier indices valid
            name = os.path.basename(asm)[:-2]
            code, err = m2c(asm)
            if code is None:
                print(f'  m2c failed {name}: {err}'); failed += 1; continue
            block = [DRAFT_IF.format(name), lines[i], '#else', MARK, '#include "m2c_macros.h"',
                     code, '#endif']
            lines[i:i + 1] = block
            done += 1
            print(f'  drafted {name}', flush=True)
        open(path, 'w').write('\n'.join(lines))
    print(f'drafted {done}, m2c failed {failed}')


def blocks(lines):
    """[(if line, else line, endif line, name, enabled)] for our blocks."""
    out = []
    for i, line in enumerate(lines):
        m = BLOCK_IF.match(line)
        if not m:
            continue
        depth, els = 0, None
        for j in range(i, len(lines)):
            s = lines[j].strip()
            if re.match(r'#\s*if', s):
                depth += 1
            elif re.match(r'#\s*else', s) and depth == 1:
                els = j
            elif re.match(r'#\s*endif', s):
                depth -= 1
                if depth == 0:
                    out.append((i, els, j, m.group(1) or m.group(2), m.group(2) is not None))
                    break
    return out


def compile_errors(rel):
    obj = f'build/us/{rel}.o'
    if os.path.exists(os.path.join(ROOT, obj)):
        os.remove(os.path.join(ROOT, obj))
    r = run(['make', 'NON_MATCHING=1', obj])
    if r.returncode == 0:
        return []
    text = r.stdout + r.stderr
    lines = [int(n) for n in re.findall(rf'{re.escape(rel)}, line (\d+)', text)]
    return lines or [-1]


def cmd_promote(args):
    files = args.files or sorted(
        os.path.relpath(p, ROOT) for p in glob.glob(os.path.join(ROOT, 'src/**/*.c'), recursive=True)
        if MARK in open(p, errors='replace').read())
    for rel in files:
        path = os.path.join(ROOT, rel)
        lines = open(path).read().split('\n')
        for b in blocks(lines):
            if b[4] and b[1] is not None and lines[b[1] + 1] == MARK and \
                    set(re.findall(r'\b(?:M2C|GLUE)_\w+', '\n'.join(lines[b[1]:b[2]]))) - OK_MACROS:
                lines[b[0]] = DRAFT_IF.format(b[3])
        open(path, 'w').write('\n'.join(lines))
        drafts = [b for b in blocks(lines) if not b[4]]
        # m2c's error markers (M2C_ERROR(...) etc.) would compile as calls to an
        # undeclared function, so such drafts need a hand fix before anything else.
        unsure = [b for b in drafts
                  if set(re.findall(r'\b(?:M2C|GLUE)_\w+', '\n'.join(lines[b[1]:b[2]]))) - OK_MACROS]
        drafts = [b for b in drafts if b not in unsure]
        if unsure:
            print(f'{rel}: {len(unsure)} drafts have m2c error markers: '
                  + ', '.join(b[3] for b in unsure))
        if not drafts:
            continue
        for b in drafts:
            lines[b[0]] = ENABLED_IF.format(b[3])
        open(path, 'w').write('\n'.join(lines))
        demoted = []
        for _ in range(len(drafts) + 1):
            errs = compile_errors(rel)
            if not errs:
                break
            lines = open(path).read().split('\n')
            enabled = [b for b in blocks(lines) if b[4] and b[3] in {d[3] for d in drafts}]
            bad = {b for b in enabled for e in errs if b[1] is not None and b[1] < e <= b[2] + 1}
            if not bad:
                # Error outside any draft (e.g. a clashing declaration): demote all, report.
                bad = set(enabled)
            for b in bad:
                lines[b[0]] = DRAFT_IF.format(b[3])
                demoted.append(b[3])
            open(path, 'w').write('\n'.join(lines))
        ok = len(drafts) - len(demoted)
        print(f'{rel}: {ok} enabled, {len(demoted)} still drafts' +
              (f' ({", ".join(sorted(demoted))})' if demoted else ''), flush=True)


def cmd_reset(args):
    """Turn m2c drafts (enabled or not) back into their bare GLOBAL_ASM pragma."""
    n = 0
    for p in glob.glob(os.path.join(ROOT, 'src/**/*.c'), recursive=True):
        lines = open(p, errors='replace').read().split('\n')
        changed = False
        for b in reversed(blocks(lines)):
            if b[1] is not None and lines[b[1] + 1] == MARK and (not args.funcs or b[3] in args.funcs):
                lines[b[0]:b[2] + 1] = [lines[b[0] + 1]]
                changed = True; n += 1
        if changed:
            open(p, 'w').write('\n'.join(lines))
    print(f'reset {n} drafts')


def cmd_status(args):
    en = dr = 0
    for p in glob.glob(os.path.join(ROOT, 'src/**/*.c'), recursive=True):
        for b in blocks(open(p, errors='replace').read().split('\n')):
            if b[4]:
                en += 1
            else:
                dr += 1
    print(f'enabled (C used in NON_MATCHING): {en}, draft only: {dr}')


def main():
    ap = argparse.ArgumentParser()
    sub = ap.add_subparsers(dest='cmd', required=True)
    d = sub.add_parser('draft'); d.add_argument('funcs', nargs='*')
    d.add_argument('--min-size', type=int, default=0); d.add_argument('--overlay')
    p = sub.add_parser('promote'); p.add_argument('files', nargs='*')
    r = sub.add_parser('reset'); r.add_argument('funcs', nargs='*')
    sub.add_parser('status')
    a = ap.parse_args()
    {'draft': cmd_draft, 'promote': cmd_promote, 'reset': cmd_reset, 'status': cmd_status}[a.cmd](a)


if __name__ == '__main__':
    main()
