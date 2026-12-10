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
  python3 tools/m2c_draft.py fixup
      Mechanical rewrites in disabled drafts so more of them compile (invented
      type names, undeclared stack slots, exact bit casts). Run promote after.
  python3 tools/m2c_draft.py check [--keep] func ...
      Compile one draft alone and print IDO's errors next to the source lines.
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
BROKEN_LIST = os.path.join(ROOT, 'tools/m2c_broken.txt')  # drafts that compile but misbehave


def broken():
    if not os.path.exists(BROKEN_LIST):
        return set()
    return {l.split()[0] for l in open(BROKEN_LIST) if l.strip() and not l.startswith('#')}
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
        bad_list = broken()
        for b in blocks(lines):  # never leave a known-broken draft enabled
            if b[4] and b[3] in bad_list and lines[b[1] + 1] == MARK:
                lines[b[0]] = DRAFT_IF.format(b[3])
        open(path, 'w').write('\n'.join(lines))
        drafts = [b for b in blocks(lines) if not b[4] and b[3] not in bad_list]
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
        # An error IDO can't pin on one draft switches off a whole batch, so give
        # every switched-off draft another chance on its own.
        for name in list(demoted):
            lines = open(path).read().split('\n')
            b = next((b for b in blocks(lines) if b[3] == name and not b[4]), None)
            if b is None:
                continue
            lines[b[0]] = ENABLED_IF.format(name)
            open(path, 'w').write('\n'.join(lines))
            if compile_errors(rel):
                lines[b[0]] = DRAFT_IF.format(name)
                open(path, 'w').write('\n'.join(lines))
            else:
                demoted.remove(name)
        if demoted:
            compile_errors(rel)  # leave a fresh object for the final state
        ok = len(drafts) - len(demoted)
        print(f'{rel}: {ok} enabled, {len(demoted)} still drafts' +
              (f' ({", ".join(sorted(demoted))})' if demoted else ''), flush=True)


C_WORDS = {'if', 'else', 'while', 'for', 'do', 'return', 'switch', 'case', 'default', 'goto', 'break',
           'continue', 'sizeof', 'struct', 'union', 'enum', 'static', 'extern', 'const', 'volatile',
           'void', 'char', 'short', 'int', 'long', 'float', 'double', 'signed', 'unsigned'}


def known_types():
    """Type names the code base defines (typedefs and struct/union tags)."""
    names = set()
    paths = glob.glob(os.path.join(ROOT, 'include/**/*.h'), recursive=True) + \
        glob.glob(os.path.join(ROOT, 'src/**/*.[ch]'), recursive=True)
    for p in paths:
        t = open(p, errors='replace').read()
        names.update(re.findall(r'}\s*(\w+)\s*;', t))
        names.update(re.findall(r'typedef\s+[^;{]*?\b(\w+)\s*;', t))
        names.update(re.findall(r'typedef\s+[^;{(]*\(\s*\*\s*(\w+)\s*\)', t))
        names.update(re.findall(r'\b(?:struct|union)\s+(\w+)', t))
    return names


def fixup_draft(body, types):
    """Mechanical rewrites that make m2c output compile under IDO without changing
    what it does. Returns (new body, extra file-scope lines)."""
    body = body.replace('M2C_BITWISE(f32, ', 'm2c_bits_to_f32(')
    body = body.replace('M2C_BITWISE(s16 *, ', 'm2c_ptr_s16(')
    body = body.replace('GLUE_F64(', 'm2c_glue_f64(')
    extra = []
    # Type names m2c invented (ARG0_80028648, ...): bytes, since every field access
    # through them is already an exact-offset M2C_FIELD.
    # Only real type positions: casts `(T *)`, local declarations at the top of the
    # function, and the parameter list. Never expressions: `(x * y)` is a multiply.
    sig, _, rest = body.partition('{')
    decls = rest[:len(rest) - len(rest.lstrip())] + rest.lstrip()
    decl_part = []
    for line in decls.split('\n'):
        if line.strip() and not re.match(r'\s*(?:struct\s+)?\w+[\s\*]+\w+(\[[^\]]*\])?\s*;', line):
            break
        decl_part.append(line)
    cands = set(re.findall(r'\(\s*(?:struct\s+)?([A-Za-z_]\w*)\s*\*+\s*\)', body))
    cands |= set(re.findall(r'^\s*(?:struct\s+)?([A-Za-z_]\w*)\s*\*+\s*\w+\s*;', '\n'.join(decl_part), re.M))
    cands |= set(re.findall(r'[(,]\s*(?:struct\s+)?([A-Za-z_]\w*)\s*\*+\s*\w+\s*(?=[,)])', sig))
    for name in sorted(cands):
        # Invented type names start with a capital (ARG0_80028648); variables don't,
        # except globals (D_..., gFoo), which are never types.
        if name in types or name in C_WORDS or name.startswith(('M2C_', 'D_')) \
                or not name[0].isupper():
            continue
        body = re.sub(rf'\bstruct\s+{name}\b', name, body)
        extra += [f'#ifndef M2CT_{name}', f'#define M2CT_{name}', f'typedef u8 {name};', '#endif']
    # Stack slots m2c refers to but never declared.
    used = set(re.findall(r'\bunksp[0-9A-F]+\b', body))
    declared = set(re.findall(r'^\s*[\w\s\*]+?\b(unksp[0-9A-F]+)\s*[;\[]', body, re.M))
    missing = sorted(used - declared)
    if missing:
        i = body.index('{') + 1
        body = body[:i] + ''.join(f'\n    s32 {n}; /* m2c: undeclared stack slot */' for n in missing) + body[i:]
    return body, extra


def cmd_fixup(args):
    types = known_types()
    n = 0
    for p in glob.glob(os.path.join(ROOT, 'src/**/*.c'), recursive=True):
        lines = open(p, errors='replace').read().split('\n')
        changed = False
        for b in reversed(blocks(lines)):
            if b[4] or b[1] is None or lines[b[1] + 1] != MARK:
                continue
            head = b[1] + 3  # after '#else', MARK, '#include "m2c_macros.h"'
            if lines[b[1] + 2] != '#include "m2c_macros.h"':
                continue
            body = '\n'.join(lines[head:b[2]])
            new, extra = fixup_draft(body, types)
            if new != body or extra:
                lines[head:b[2]] = extra + new.split('\n')
                changed = True; n += 1
        if changed:
            open(p, 'w').write('\n'.join(lines))
    print(f'fixed up {n} drafts')


def find_block(name):
    for p in glob.glob(os.path.join(ROOT, 'src/**/*.c'), recursive=True):
        lines = open(p, errors='replace').read().split('\n')
        for b in blocks(lines):
            if b[3] == name:
                return p, lines, b
    return None, None, None


def cmd_check(args):
    """Compile one draft on its own and show IDO's errors with the source lines."""
    for name in args.funcs:
        path, lines, b = find_block(name)
        if path is None:
            print(f'{name}: no block'); continue
        rel = os.path.relpath(path, ROOT)
        orig = '\n'.join(lines)
        lines[b[0]] = ENABLED_IF.format(name)
        open(path, 'w').write('\n'.join(lines))
        try:
            obj = f'build/us/{rel}.o'
            if os.path.exists(os.path.join(ROOT, obj)):
                os.remove(os.path.join(ROOT, obj))
            r = run(['make', 'NON_MATCHING=1', obj])
        finally:
            if not args.keep or r.returncode:
                open(path, 'w').write(orig)
        if r.returncode == 0:
            print(f'{name}: compiles' + (' (left enabled)' if args.keep else '')); continue
        print(f'{name} ({rel}, lines {b[1] + 1}-{b[2] + 1}):')
        for m in re.finditer(rf'cfe: Error: {re.escape(rel)}, line (\d+): (.*)', r.stdout + r.stderr):
            ln = int(m.group(1))
            print(f'  {ln}: {m.group(2).strip()[:70]}  |  {lines[ln - 1].strip()[:100]}')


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
    sub.add_parser('fixup')
    c = sub.add_parser('check'); c.add_argument('funcs', nargs='+')
    c.add_argument('--keep', action='store_true', help='leave it enabled if it compiles')
    sub.add_parser('status')
    a = ap.parse_args()
    {'draft': cmd_draft, 'promote': cmd_promote, 'fixup': cmd_fixup, 'check': cmd_check, 'reset': cmd_reset, 'status': cmd_status}[a.cmd](a)


if __name__ == '__main__':
    main()
