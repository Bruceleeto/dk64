#!/usr/bin/env python3
"""Import a function's C from the decomp_dk64 repo (../decomp_dk64), unchanged.

That repo is a separate, fully matching DK64 decomp with its own names and types.
Its C is not rewritten into ours; instead each imported function gets its own
translation unit, imported/<seg>/<our name>.c: the source file it lives in there,
with every other function body removed and every data definition turned into an
extern declaration, so that it compiles against that repo's headers (vendored in
imported/include) without duplicating any code or state. After compiling, its
symbol names are mapped to ours by address (imported/<seg>/<our name>.syms).

Only NON_MATCHING builds link these objects, right after the file that holds the
function's GLOBAL_ASM; NM_OFF=<our name> still switches a function back to asm.

  python3 tools/import_fn.py add FUNC...    generate, verify, switch the host file over
  python3 tools/import_fn.py verify FUNC... recheck already imported functions
  python3 tools/import_fn.py ld IN.ld OUT.ld SYMS.ld   (Makefile) NON_MATCHING link script
  python3 tools/import_fn.py obj SRC OBJ    (Makefile) rename symbols of a compiled object

`add` needs the matching ELF (plain `make` first). Verification: the object, linked
at the function's original address with every external symbol at its original
address, must reproduce the original instruction words exactly; only words that
refer to the object's own .rodata (float constants, jump tables) are not compared.
"""
import glob
import os
import re
import shutil
import subprocess
import tempfile
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
THEIR = os.environ.get('DK64_THEIR_REPO', os.path.join(os.path.dirname(ROOT), 'decomp_dk64'))
# Optional: a build of that repo, for symbols its symbol_addrs files don't list.
THEIR_BUILD = os.environ.get('DK64_THEIR_BUILD', '')
ELF = os.environ.get('DK64_MATCHING_ELF', os.path.join(ROOT, 'build/us/donkeykong64.us.elf'))
CC = os.path.join(ROOT, 'ido/ido5.3_recomp/cc')
CFLAGS = ['-c', '-Wab,-r4300_mul', '-non_shared', '-G', '0', '-Xcpluscomm', '-signed',
          '-woff', '649,654,838,807', '-O2', '-mips2', '-I', os.path.join(ROOT, 'imported/include'),
          '-D_FINALROM', '-DF3DEX_GBI_2', '-DTARGET_N64', '-D_MIPS_SZLONG=32']
CROSS = 'mips-linux-gnu-'

# our segment (src/ dir, ELF section) -> their src dir and symbol file
SEGS = {
    'dk64_boot': ('boot', 'symbol_addrs.us.txt'),
    'global_asm': ('global', 'symbol_addrs.us.txt'),
}
for _o in ('menu', 'multiplayer', 'minecart', 'bonus', 'race', 'critter', 'boss', 'arcade', 'jetpac'):
    SEGS[_o] = (_o, f'symbol_addrs.{_o}.us.txt')
OVERLAY_BASE = 0x80024000
GLOBAL_BASE = 0x805FB300


def run(cmd, **kw):
    return subprocess.run(cmd, capture_output=True, text=True, cwd=ROOT, **kw)


def die(msg):
    raise SystemExit(f'error: {msg}')


# ---------------------------------------------------------------- our side

def our_symbols():
    """name -> (addr, seg) and (seg, addr) -> [names] from the matching ELF."""
    out = run([CROSS + 'readelf', '-SsW', ELF]).stdout
    secs = {}
    for m in re.finditer(r'^\s*\[\s*(\d+)\]\s+(\S+)', out, re.M):
        secs[m.group(1)] = m.group(2).lstrip('.')
    volatile = set()
    for p in glob.glob(os.path.join(ROOT, 'asm/nonmatchings/**/*.s'), recursive=True):
        volatile.update(re.findall(r'^\s*(?:dlabel|jlabel|glabel\s+\w+\s*,\s*local)\s+(\w+)',
                                   open(p, errors='replace').read(), re.M))
    by_name, by_addr = {}, {}
    for m in re.finditer(r'^\s*\d+:\s+([0-9a-f]{8})\s+\d+\s+(\w+)\s+(\w+)\s+\w+\s+(\w+)\s+(\S+)', out, re.M):
        addr, typ, bind, ndx, name = int(m.group(1), 16), m.group(2), m.group(3), m.group(4), m.group(5)
        if typ in ('SECTION', 'FILE') or name.startswith(('.', '$')) or name in volatile:
            continue
        if re.match(r'^(L|jtbl_|\.L)[0-9A-F]', name):
            continue
        if ndx == 'ABS':
            seg = seg_of_name(name) or seg_of_addr(addr)
        else:
            sec = secs.get(ndx, '')
            seg = re.sub(r'_bss$', '', sec)
            if seg == 'entry':
                seg = 'dk64_boot'
        if seg not in SEGS:
            if LINKER_NAME.fullmatch(name):
                by_name.setdefault(name, (addr, None))  # segment bounds: looked up by name only
            continue
        by_name.setdefault(name, (addr, seg))
        # File-local (static) symbols can't be linked to from another object.
        if bind != 'LOCAL':
            by_addr.setdefault((seg, addr), []).append(name)
    return by_name, by_addr


def seg_of_name(name):
    m = re.match(r'(?:func|D)_(\w+?)_[0-9A-F]{8}$', name)
    return m.group(1) if m and m.group(1) in SEGS else None


def seg_of_addr(addr):
    if addr >= GLOBAL_BASE:
        return 'global_asm'
    if addr < OVERLAY_BASE:
        return 'dk64_boot'
    return None  # overlay range: ambiguous without a name


LINKER_NAME = re.compile(r'\w+_(?:VRAM(?:_END)?|[A-Za-z]+_(?:START|END)|[a-z]+_VRAM)')
# Their segment names -> ours, for linker-defined bounds.
THEIR_SEG = {'boot': 'dk64_boot', 'global': 'global_asm'}


def best_name(names):
    # Prefer a real name over a placeholder, a function/data name over anything else,
    # and anything over a linker-defined segment bound that happens to share the address.
    return sorted(names, key=lambda n: (bool(LINKER_NAME.fullmatch(n)), n.startswith(('func_', 'D_')),
                                        len(n), n))[0]


def resolve_ours(addr, seg, by_addr):
    """Our symbol (name, offset) for an address seen from segment `seg`."""
    order = [seg] + [s for s in ('global_asm', 'dk64_boot') if s != seg]
    for s in order:
        if (s, addr) in by_addr:
            return best_name(by_addr[(s, addr)]), 0
    # Nearest symbol below, same segment, within 0x1000: arrays and struct fields.
    s = seg if (addr >= OVERLAY_BASE and addr < GLOBAL_BASE and seg not in ('global_asm', 'dk64_boot')) \
        else seg_of_addr(addr) or seg
    best = None
    for (ss, a), names in by_addr.items():
        if ss == s and a <= addr and addr - a < 0x1000 and (best is None or a > best[0]):
            best = (a, names)
    if best:
        return best_name(best[1]), addr - best[0]
    # Overlay address seen from global code: only if exactly one overlay has it.
    hits = [names for (ss, a), names in by_addr.items()
            if a == addr and ss not in ('global_asm', 'dk64_boot')]
    if len(hits) == 1:
        return best_name(hits[0]), 0
    return None, None


def obj_text(obj):
    tmp = obj + '.text.bin'
    run([CROSS + 'objcopy', '-O', 'binary', '-j', '.text', obj, tmp])
    b = open(tmp, 'rb').read()
    os.remove(tmp)
    return b


def sext16(v):
    return v - 0x10000 if v & 0x8000 else v


def derive_addrs(obj, tsym, addr, words):
    """Address of each external symbol, read off the original instructions at the
    places the object refers to it (jal targets, %hi/%lo pairs)."""
    text = obj_text(obj)
    ow = lambda off: int.from_bytes(text[off:off + 4], 'big')
    rels = [r for r in text_relocs(obj) if not r[2].startswith('.')]
    out = {}
    for i, (off, typ, sym) in enumerate(rels):
        k = (off - tsym) // 4
        if sym in out or not 0 <= k < len(words):
            continue
        # Only where the original has the same instruction (opcode, registers):
        # elsewhere the code doesn't line up and the word says nothing.
        if typ == 'R_MIPS_26':
            if words[k] >> 26 != ow(off) >> 26:
                continue
            add = (ow(off) & 0x3FFFFFF) << 2
            out[sym] = (((addr + k * 4) & 0xF0000000) | ((words[k] & 0x3FFFFFF) << 2)) - add
        elif typ == 'R_MIPS_HI16':
            lo = next((r for r in rels[i + 1:] if r[1] == 'R_MIPS_LO16' and r[2] == sym), None)
            j = (lo[0] - tsym) // 4 if lo else -1
            if 0 <= j < len(words) and words[k] >> 16 == ow(off) >> 16 \
                    and words[j] >> 16 == ow(lo[0]) >> 16:
                add = ((ow(off) & 0xFFFF) << 16) + sext16(ow(lo[0]) & 0xFFFF)
                out[sym] = (((words[k] & 0xFFFF) << 16) + sext16(words[j] & 0xFFFF) - add) & 0xFFFFFFFF
    return out


def section_bases(obj, tsym, words):
    """{'.bss': addr, '.data': addr}: where the object's own .data/.bss (function-level
    statics) sit in the original, read off the original %hi/%lo pairs that use them."""
    text = obj_text(obj)
    ow = lambda off: int.from_bytes(text[off:off + 4], 'big')
    rels = text_relocs(obj)
    bases = {}
    for i, (off, typ, sym) in enumerate(rels):
        if sym not in ('.data', '.bss') or typ != 'R_MIPS_LO16':
            continue
        # Pair with the `lui` that loaded this instruction's base register.
        rs = (ow(off) >> 21) & 31
        hi = next((r for r in reversed(rels[:i]) if r[1] == 'R_MIPS_HI16' and r[2] == sym
                   and (ow(r[0]) >> 16) & 31 == rs), None)
        if hi is None:
            die(f'no %hi for the %lo of its own {sym} at +{off - tsym:X}')
        k, j = (hi[0] - tsym) // 4, (off - tsym) // 4
        if not (0 <= k < len(words) and 0 <= j < len(words)) or words[k] >> 16 != ow(hi[0]) >> 16 \
                or words[j] >> 16 != ow(off) >> 16:
            die(f'code using its own {sym} does not line up with the original at +{off - tsym:X}')
        add = ((ow(hi[0]) & 0xFFFF) << 16) + sext16(ow(off) & 0xFFFF)
        base = (((words[k] & 0xFFFF) << 16) + sext16(words[j] & 0xFFFF) - add) & 0xFFFFFFFF
        bases.setdefault(sym, set()).add(base)
    for sym, b in bases.items():
        if len(b) != 1:
            die(f'its own {sym} maps to several original addresses: {sorted(map(hex, b))}')
    return {sym: b.pop() for sym, b in bases.items()}


def find_host(name):
    """(host .c path, asm .s path, our segment) for one of our functions."""
    for p in glob.glob(os.path.join(ROOT, 'src/**/*.c'), recursive=True):
        t = open(p, errors='replace').read()
        m = re.search(rf'#pragma GLOBAL_ASM\("(asm/nonmatchings/[^"]*/{re.escape(name)}\.s)"\)', t)
        if m:
            seg = os.path.relpath(p, os.path.join(ROOT, 'src')).split(os.sep)[0]
            return p, os.path.join(ROOT, m.group(1)), seg
    die(f'{name}: no GLOBAL_ASM pragma for it in src/')


def original_words(asm):
    # Only the function's own .text: rodata (jump tables, floats) may come first.
    name = os.path.basename(asm)[:-2]
    words, on = [], False
    for line in open(asm, errors='replace'):
        if re.match(rf'\s*glabel\s+{re.escape(name)}\b', line):
            on = True; continue
        if on and re.match(r'\s*\.section\b', line):
            break
        if not on:
            continue
        m = re.match(r'\s*/\* [0-9A-F]+ ([0-9A-F]{8}) ([0-9A-F]{8}) \*/', line)
        if m:
            words.append((int(m.group(1), 16), int(m.group(2), 16)))
    if not words:
        die(f'{asm}: no instruction words')
    return words[0][0], [w for _, w in words]


# ---------------------------------------------------------------- their side

def their_symbols(seg):
    """name -> addr as seen from their segment `seg` (own symbols first)."""
    tdir, sfile = SEGS[seg]
    syms = {}
    tseg = {}
    files = [sfile] + ([] if sfile == 'symbol_addrs.us.txt' else ['symbol_addrs.us.txt'])
    for f in reversed(files):  # own segment last so it wins
        for line in open(os.path.join(THEIR, f)):
            m = re.match(r'\s*(\w+)\s*=\s*0x([0-9A-Fa-f]+);', line)
            if m:
                a = int(m.group(2), 16)
                syms[m.group(1)] = a
                tseg[m.group(1)] = (next(k for k, v in SEGS.items() if v[1] == f) if f != 'symbol_addrs.us.txt'
                                    else seg_of_addr(a) or 'dk64_boot')
    their_symbols.seg = tseg
    if THEIR_BUILD:
        elf = os.path.join(THEIR_BUILD, 'build', ('global' if tdir == 'global' else
                                                 'dk64.us' if tdir == 'boot' else tdir) + '.elf')
        if os.path.exists(elf):
            for line in run([CROSS + 'nm', elf]).stdout.split('\n'):
                p = line.split()
                if len(p) == 3 and p[2] not in syms:
                    syms[p[2]] = int(p[0], 16)
    return syms


def def_pattern(n):
    # also old-style (K&R) definitions: `T f(a, b)\n T a;\n T b;\n{`
    return re.compile(rf'^[A-Za-z_][\w \t\*]*\b{re.escape(n)}\s*\([^;{{]*?\)\s*(?:[^{{}};]*;\s*)*\{{', re.M)


_their_text = {}


def their_texts(seg):
    tdir = SEGS[seg][0]
    if tdir not in _their_text:
        _their_text[tdir] = [open(p, errors='replace').read() for p in
                             sorted(glob.glob(os.path.join(THEIR, 'src', tdir, '**/*.c'), recursive=True))]
    return _their_text[tdir]


def their_source(seg, their_name):
    tdir = SEGS[seg][0]
    pat = def_pattern(their_name)
    for p in sorted(glob.glob(os.path.join(THEIR, 'src', tdir, '**/*.c'), recursive=True)):
        if pat.search(open(p, errors='replace').read()):
            return p
    die(f'{their_name}: no definition under {THEIR}/src/{tdir}')


# ---------------------------------------------------------------- stripping

def top_level_items(text):
    """Split C source into top-level items: ('pp', text) for preprocessor lines,
    ('func', text, name) for function definitions and ('decl', text) otherwise."""
    items, i, n, start = [], 0, len(text), 0
    depth = 0
    paren = 0
    knr = None
    last_sig = ''  # last significant char at depth 0

    def flush(kind, end, name=None):
        nonlocal start
        chunk = text[start:end]
        if chunk.strip():
            items.append((kind, chunk, name) if name else (kind, chunk))
        start = end

    while i < n:
        c = text[i]
        if text.startswith('//', i):
            j = text.find('\n', i); i = n if j < 0 else j; continue
        if text.startswith('/*', i):
            j = text.find('*/', i + 2); i = n if j < 0 else j + 2; continue
        if c in '"\'':
            j = i + 1
            while j < n and text[j] != c:
                j += 2 if text[j] == '\\' else 1
            i = j + 1; continue
        if c == '#' and depth == 0 and paren == 0 and text[text.rfind('\n', 0, i) + 1:i].strip() == '':
            if strip_comments(text[start:i]).strip():
                # a directive inside a declaration: keep it in the declaration, unscanned
                e = text.find('\n', i)
                i = n if e < 0 else e + 1
                continue
            else:
                ls = text.rfind('\n', 0, i) + 1
                j = i
                while True:
                    e = text.find('\n', j)
                    if e < 0:
                        e = n; break
                    if text[e - 1] == '\\':
                        j = e + 1; continue
                    break
                start = ls
                flush('pp', e + 1 if e < n else n)
                i = e + 1; continue
        if c == '(':
            paren += 1
        elif c == ')':
            paren -= 1
        elif c == '{':
            if depth == 0 and paren == 0 and (last_sig == ')' or knr):
                # function body: find its end
                d, j = 0, i
                while j < n:
                    cj = text[j]
                    if text.startswith('//', j):
                        j = text.find('\n', j); j = n if j < 0 else j; continue
                    if text.startswith('/*', j):
                        j = text.find('*/', j + 2) + 2; continue
                    if cj in '"\'':
                        k = j + 1
                        while k < n and text[k] != cj:
                            k += 2 if text[k] == '\\' else 1
                        j = k + 1; continue
                    if cj == '{':
                        d += 1
                    elif cj == '}':
                        d -= 1
                        if d == 0:
                            break
                    j += 1
                head = text[start:i]
                name = knr or func_name(head)
                knr = None
                flush('func', j + 1, name)
                i = j + 1; last_sig = '}'; continue
            depth += 1
        elif c == '}':
            depth -= 1
        elif c == ';' and depth == 0 and paren == 0:
            # Old-style (K&R) definition: `T f(a, b) T a; T b; {`. Its parameter
            # declarations end in ';' but belong to the function.
            m = KNR.match(strip_comments(text[start:i]))
            if knr or (m and m.group(2) != 'void'):
                knr = knr or m.group(1)
                i += 1; last_sig = ';'; continue
            flush('decl', i + 1)
            i += 1; last_sig = ';'; continue
        if depth == 0 and not c.isspace():
            last_sig = c
        i += 1
    if text[start:].strip():
        items.append(('decl', text[start:]))
    return items


KNR = re.compile(r'\s*(?:[\w\*]+\s+)*\**\s*(\w+)\s*\(\s*(\w+(?:\s*,\s*\w+)*)\s*\)\s*\S', re.S)


TAMPER = re.compile(r'\bif\s*\(\s*(\w+)\s*!=\s*(0x624C9A6C|0x3D6E227F|0xA1C0EB24)\s*\)')


def defuse_tamper(text):
    """The game sums its own code and misbehaves on a mismatch; any moved code trips
    it. Imported objects are only linked into NON_MATCHING builds, so always off."""
    return TAMPER.sub(r'if (0 /* anti-tamper off: code moves */ && \1 != \2)', text)


def strip_comments(s):
    return re.sub(r'//[^\n]*|/\*.*?\*/', ' ', s, flags=re.S)


def func_name(head):
    h = strip_comments(head).rstrip()
    assert h.endswith(')')
    d, k = 0, len(h) - 1
    while k >= 0:
        if h[k] == ')':
            d += 1
        elif h[k] == '(':
            d -= 1
            if d == 0:
                break
        k -= 1
    m = re.search(r'(\w+)\s*$', h[:k])
    return m.group(1) if m else None


def depth0_find(s, ch):
    d = 0
    for k, c in enumerate(s):
        if c in '([{':
            d += 1
        elif c in ')]}':
            d -= 1
        elif c == ch and d == 0:
            return k
    return -1


def decl_name(decl):
    m = re.search(r'\(\s*\*\s*(\w+)', decl) or re.search(r'(\w+)\s*(?:\[[^\]]*\]\s*)*$', decl)
    return m.group(1) if m else None


def sized(decl, init):
    """`T x[]` with its initializer -> `T x[N]` (N counted from the initializer)."""
    if not re.search(r'\[\s*\]\s*$', decl) or init is None:
        return decl
    init = strip_comments(init).strip()
    if init.startswith('"'):
        n = len(bytes(init[1:init.rindex('"')], 'utf-8').decode('unicode_escape')) + 1
    else:
        inner = init[init.index('{') + 1:init.rindex('}')].strip().rstrip(',')
        n, d = (1 if inner else 0), 0
        for c in inner:
            d += c in '([{'
            d -= c in ')]}'
            n += c == ',' and d == 0
    return re.sub(r'\[\s*\]\s*$', f'[{n}]', decl)


def transform_decl(text, used=frozenset(), init_copies=False):
    """A top-level declaration, made safe to compile alongside our own data."""
    s = strip_comments(text).strip()
    if not s or s.startswith(('typedef', 'extern')):
        return text
    if re.match(r'(struct|union|enum)\b[^;{=]*\{', s) and re.search(r'\}\s*;$', s):
        return text  # a type definition without declarators
    eq = depth0_find(s, '=')
    decl = s if eq < 0 else s[:eq]
    if eq >= 0:
        decl = sized(decl.rstrip(), s[eq + 1:].rstrip().rstrip(';'))
    m = re.search(r'\b(\w+)\s*\(', decl)
    if eq < 0 and m and m.group(1) not in ('ALIGNED', '__attribute__') \
            and not re.match(r'\s*\*', decl[m.end():]):
        # prototype
        return re.sub(r'^\s*static\s+', '', s) + '\n'
    decl = re.sub(r'\bstatic\s+', '', decl).rstrip().rstrip(';').rstrip()
    # IDO generates different code for data defined in the same file than for
    # extern data, so what the function uses stays defined (without its
    # initializer); tools/import_fn.py obj makes those symbols weak, so they
    # resolve to our real data. An array sized only by its initializer can't.
    # Only data the imported function uses stays a definition (made weak later).
    if decl_name(decl) not in used or re.search(r'\[\s*\]\s*$', decl):
        return f'extern {decl};\n'
    # With function-level statics in .bss, the copies go to .data (zero initializer)
    # so .bss holds only the statics, laid out as in the original.
    return f'{decl} = {{0}};\n' if init_copies else f'{decl};\n'


def strip_unit(text, keep):
    out = []
    items = top_level_items(text)
    body = next((it[1] for it in items if it[0] == 'func' and it[2] == keep), '')
    used = frozenset(re.findall(r'\b\w+\b', strip_comments(body[find_body_open(body):]))) if body else frozenset()
    statics = bool(re.search(r'^\s+static\s+(?!const\b)', strip_comments(body), re.M))
    for it in items:
        if out and not out[-1].endswith('\n'):
            out.append('\n')
        if it[0] == 'pp':
            out.append(it[1])
        elif it[0] == 'func':
            if it[2] == keep:
                out.append(it[1] + '\n')
            else:
                head = strip_comments(it[1][:find_body_open(it[1])]).strip()
                if not head.endswith(')'):  # K&R: declare without parameters
                    head = head[:head.index('(', head.index(it[2])) + 1] + ')'
                out.append(re.sub(r'^static\s+', '', head) + ';\n')
        else:
            out.append(transform_decl(it[1], used, statics))
    return ''.join(out)


def find_body_open(chunk):
    """Index of the '{' that opens a function body in a 'func' chunk."""
    s = chunk
    i, d = 0, 0
    while i < len(s):
        if s.startswith('//', i):
            i = s.find('\n', i); continue
        if s.startswith('/*', i):
            i = s.find('*/', i) + 2; continue
        if s[i] == '(':
            d += 1
        elif s[i] == ')':
            d -= 1
        elif s[i] == '{' and d == 0:
            return i
        i += 1
    die('no function body')


# ---------------------------------------------------------------- object checks

def nm(obj):
    syms = []
    for line in run([CROSS + 'nm', obj]).stdout.split('\n'):
        p = line.split()
        if len(p) == 2:
            syms.append((None, p[0], p[1]))
        elif len(p) == 3:
            syms.append((int(p[0], 16), p[1], p[2]))
    return syms


def compile_unit(src, obj, defines=()):
    r = run([CC] + CFLAGS + list(defines) + ['-o', obj, src])
    if r.returncode:
        die(f'{src}: compile failed\n{r.stdout}{r.stderr}')


def text_relocs(obj):
    """[(offset, type, symbol)] for .text."""
    out = run([CROSS + 'readelf', '-rW', obj]).stdout
    rel, cur = [], None
    for line in out.split('\n'):
        if line.startswith('Relocation section'):
            cur = re.search(r"'([^']+)'", line).group(1)
            continue
        m = re.match(r'([0-9a-f]{8})\s+[0-9a-f]+\s+(\S+)\s+[0-9a-f]+\s+(\S+)', line)
        if m and cur == '.rel.text':
            rel.append((int(m.group(1), 16), m.group(2), m.group(3)))
    return rel


def their_full_check(rel_src, their_name, addr, words):
    """Their own object for the whole file (THEIR_BUILD): every word of the function
    must equal the original, relocated fields aside; returns the addresses its
    relocations read off the original code. This proves their C and the symbol
    mapping when our cut-down copy compiles with different register allocation."""
    if not THEIR_BUILD:
        die('loose import needs DK64_THEIR_BUILD')
    tobj = os.path.join(THEIR_BUILD, 'build', rel_src[:-2] + '.o')
    if not os.path.exists(tobj):
        die(f'no {tobj}')
    tsym = next((a for a, t, n in nm(tobj) if n == their_name and t in 'Tt'), None)
    if tsym is None:
        die(f'{their_name} not in {tobj}')
    text = obj_text(tobj)
    rels = {off - tsym: typ for off, typ, sym in text_relocs(tobj) if tsym <= off < tsym + 4 * len(words)}
    bad = []
    for k, w in enumerate(words):
        t = int.from_bytes(text[tsym + 4 * k:tsym + 4 * k + 4], 'big') if tsym + 4 * k + 4 <= len(text) else None
        typ = rels.get(4 * k)
        if t is None:
            ok = w == 0
        elif typ == 'R_MIPS_26':
            ok = t >> 26 == w >> 26
        elif typ in ('R_MIPS_HI16', 'R_MIPS_LO16'):
            ok = t >> 16 == w >> 16
        else:
            ok = t == w
        if not ok:
            bad.append((addr + 4 * k, w, t))
    if bad:
        die(f'their own build differs from the original in {len(bad)} words, e.g. ' +
            ', '.join(f'{a:08X}: {w:08X} vs {t if t is None else format(t, "08X")}' for a, w, t in bad[:4]))
    return derive_addrs(tobj, tsym, addr, words)


# ---------------------------------------------------------------- commands

def import_one(name, write=True, loose=False):
    by_name, by_addr = our_symbols()
    if name not in by_name:
        die(f'{name}: not in {ELF} (build matching first)')
    addr, seg = by_name[name]
    host, asm, hseg = find_host(name)
    seg = hseg
    start, words = original_words(asm)
    if start != addr:
        die(f'{name}: asm starts at {start:08X}, ELF says {addr:08X}')
    theirs = their_symbols(seg)
    their_name = next((n for n, a in theirs.items() if a == addr and their_defines(seg, n)), None)
    if their_name is None:
        die(f'{name}: no function at {addr:08X} in their symbol files')
    src = their_source(seg, their_name)
    unit = strip_unit(open(src, errors='replace').read(), their_name)
    rel_src = os.path.relpath(src, THEIR)
    path = os.path.join(ROOT, 'imported', seg, name + '.c')
    os.makedirs(os.path.dirname(path), exist_ok=True)
    head = (f'// {name}: generated by tools/import_fn.py from {rel_src} ({their_name});\n'
            f'// every other function and all data there are declarations only.\n'
            f'#ifndef NMOFF_{name}\n')
    open(path, 'w').write(head + unit + f'\n#endif\n')
    tmpdir = tempfile.mkdtemp(prefix='import_fn_')
    obj = os.path.join(tmpdir, f'{name}.o')
    compile_unit(path, obj)
    syms = nm(obj)
    defined = [(a, t, n) for a, t, n in syms if t not in 'Uu']
    weak = [n for a, t, n in defined if t in 'BDC' and n != their_name]
    bad = [(t, n) for a, t, n in defined
           if n != their_name and t not in 'trnBDC' and not n.startswith(('.', '$'))]
    if bad:
        die(f'{name}: object still defines {bad} (data or functions the stripper kept)')
    undef = [n for a, t, n in syms if t == 'U'] + weak
    tsym = next(a for a, t, n in defined if n == their_name)  # offset in the object
    derived = derive_addrs(obj, tsym, addr, words)
    if loose:
        # Our copy may not line up with the original: take every address from their
        # own full build, which does (checked word by word).
        derived = their_full_check(rel_src, their_name, addr, words)
        unknown = [n for n in undef if n not in derived and not re.fullmatch(
            r'\w+?_(VRAM|VRAM_END|BSS_START|BSS_END|ROM_START|ROM_END|TEXT_START|TEXT_END|DATA_START|DATA_END)', n)]
        if unknown:
            die(f'{name}: their build does not show the original address of {unknown}')
    mapping, missing = {}, []
    tseg = getattr(their_symbols, 'seg', {})
    for n in undef:
        # What the original code itself uses wins: their symbol files have a few
        # addresses that are off (some global data by 0x40).
        m = re.fullmatch(r'(\w+?)_(VRAM|VRAM_END|BSS_START|BSS_END|ROM_START|ROM_END|TEXT_START|TEXT_END|DATA_START|DATA_END)', n)
        if m:
            ours_n = f'{THEIR_SEG.get(m.group(1), m.group(1))}_{m.group(2)}'
            if ours_n not in by_name:
                die(f'{name}: no segment bound {ours_n} of ours for their {n}')
            # Linker-defined segment bounds: ours, by name (they follow our layout).
            mapping[n] = (ours_n, 0, derived.get(n, by_name[ours_n][0]))
            continue
        a = derived.get(n, theirs.get(n))
        if a is None:
            missing.append(n); continue
        if n in by_name and by_name[n][0] == a and n in by_addr.get((by_name[n][1], a), []):
            our, off = n, 0  # same name, same place (linker symbols, libultra)
        else:
            our, off = resolve_ours(a, tseg.get(n, seg), by_addr)
        if our is None:
            missing.append(n); continue
        mapping[n] = (our, off, a)
    if missing:
        die(f'{name}: no address for {missing}')
    # Function-level statics: the object's own .data/.bss get laid over the
    # game's real data, where the original code says they are.
    bases = section_bases(obj, tsym, words)
    base_syms = {}
    for sec, b in bases.items():
        our, off = resolve_ours(b, seg, by_addr)
        if our is None:
            die(f'{name}: no symbol of ours near {b:08X} for its own {sec}')
        base_syms[sec] = (our, off, b)
    # verify
    vobj = obj + '.v.elf'
    lds = obj + '.ld'
    open(lds, 'w').write(
        'SECTIONS {\n'
        f'  .text 0x{addr - tsym:08X} : SUBALIGN(4) {{ *(.text) }}\n'
        '  .rodata 0x10000000 : { *(.rodata) }\n'
        f'  .data 0x{bases.get(".data", 0x10100000):08X} : SUBALIGN(4) {{ *(.data) }}\n'
        f'  .bss 0x{bases.get(".bss", 0x10200000):08X} : SUBALIGN(4) {{ *(.bss) *(COMMON) }}\n'
        '  /DISCARD/ : { *(.MIPS.*) *(.reginfo) *(.pdr) *(.comment) *(.mdebug) *(.gptab.*) *(.options) }\n'
        '}\n')
    defs = []
    for n, (our, off, a) in mapping.items():
        defs += ['--defsym', f'{n}=0x{a:08X}']
    r = run([CROSS + 'ld', '-b', 'elf32-tradbigmips', '--no-check-sections', '--accept-unknown-input-arch',
             '-T', lds] + defs + ['-o', vobj, obj])
    if r.returncode:
        die(f'{name}: verification link failed\n{r.stderr}')
    binf = obj + '.bin'
    run([CROSS + 'objcopy', '-O', 'binary', '-j', '.text', vobj, binf])
    got = open(binf, 'rb').read()
    sec = int(re.search(r'\.text\s+PROGBITS\s+([0-9a-f]+)', run([CROSS + 'readelf', '-SW', vobj]).stdout).group(1), 16)
    fn = next(a for a, t, n in nm(vobj) if n == their_name)
    got = got[fn - sec:]
    rels = text_relocs(obj)
    if any(sym in ('.sdata', '.sbss') for off, typ, sym in rels):
        die(f'{name}: small-data sections')
    masked = {off - tsym for off, typ, sym in rels if sym in ('.rodata', '.rdata')}
    diffs = []
    for k, w in enumerate(words):
        g = int.from_bytes(got[k * 4:k * 4 + 4], 'big') if k * 4 + 4 <= len(got) else None
        if k * 4 in masked or (g is None and w == 0):  # own rodata; trailing alignment
            continue
        if g != w:
            diffs.append((addr + k * 4, w, g))
    shutil.rmtree(tmpdir)
    if diffs and loose:
        print(f'{name}: loose: {len(diffs)} words differ (register allocation); their full build verified',
              flush=True)
    elif diffs:
        die(f'{name}: {len(diffs)} words differ from the original, e.g. ' +
            ', '.join(f'{a:08X}: {w:08X} vs {g if g is None else format(g, "08X")}' for a, w, g in diffs[:4]))
    src_text = open(path).read()
    if TAMPER.search(src_text):  # after verification: it compares the original code
        open(path, 'w').write(defuse_tamper(src_text))
    lines = [f'# host {os.path.relpath(host, ROOT)}', f'# their {their_name} {rel_src}']
    if diffs:
        lines.append(f'# loose: {len(diffs)} of {len(words)} words differ from the original (register '
                     'allocation); their full build matches it, so the C and symbols are verified')
    for n, (our, off, a) in sorted(mapping.items()):
        lines.append(f'{n} {our}' + (f'+0x{off:X}' if off else '') + (' weak' if n in weak else ''))
    lines.append(f'{their_name} {name}')
    for sec, (our, off, b) in sorted(base_syms.items()):
        lines.append(f'@section {sec} {our}' + (f'+0x{off:X}' if off else ''))
    open(path[:-2] + '.syms', 'w').write('\n'.join(lines) + '\n')
    if write:
        switch_host(host, name, seg)
    return len(words), len(masked)


_defines_cache = {}


def their_defines(seg, n):
    """Is `n` a function defined in their sources for this segment? (cheap check)"""
    key = (seg, n)
    if key not in _defines_cache:
        pat = def_pattern(n)
        _defines_cache[key] = any(pat.search(t) for t in their_texts(seg))
    return _defines_cache[key]


def switch_host(host, name, seg):
    lines = open(host).read().split('\n')
    pragma = next(i for i, l in enumerate(lines)
                  if re.match(rf'#pragma GLOBAL_ASM\("asm/nonmatchings/.*/{re.escape(name)}\.s"\)', l))
    note = f'// C: imported/{seg}/{name}.c (tools/import_fn.py)'
    # Inside an existing switch block (m2c draft or plain): replace the whole block.
    if pragma > 0 and re.match(r'#if (1 // NMDRAFT|!defined\(NONMATCHING\))', lines[pragma - 1]):
        d, j = 0, pragma - 1
        while j < len(lines):
            if lines[j].startswith('#if'):
                d += 1
            elif lines[j].startswith('#endif'):
                d -= 1
                if d == 0:
                    break
            j += 1
        lines[pragma - 1:j + 1] = [f'#if !defined(NONMATCHING) || defined(NMOFF_{name})', lines[pragma],
                                   '#else', note, '#endif']
    else:
        lines[pragma:pragma + 1] = [f'#if !defined(NONMATCHING) || defined(NMOFF_{name})', lines[pragma],
                                    '#else', note, '#endif']
    open(host, 'w').write('\n'.join(lines))


def cmd_add(names, write=True):
    ok = 0
    loose = '--loose' in names
    for n in [n for n in names if n != '--loose']:
        try:
            nw, nm_ = import_one(n, write, loose)
            print(f'{n}: imported, {nw} words verified ({nm_} refer to its own rodata)', flush=True)
            ok += 1
        except SystemExit as e:
            print(f'{n}: {e}', flush=True)
    return ok


def cmd_obj(src_syms, obj):
    """Rename an imported object's symbols to ours. Offsets go through __imp_ aliases."""
    ren, weak, seen = [], [], set()
    for line in open(src_syms):
        if line.startswith(('#', '@')) or not line.strip():
            continue
        f = line.split()
        their, our = f[0], f[1]
        # objcopy renames one to one: a second name for the same symbol goes via an alias.
        new = our if '+' not in our and our not in seen else '__imp_' + their
        seen.add(our)
        ren.append(f'{their} {new}')
        if 'weak' in f[2:]:
            weak.append(new)
    # The ports (IMPORT_PORT=1) give the game's own malloc, free and rand the names include/port_libc.h does, which
    # the libc's keep theirs.
    if os.environ.get('IMPORT_PORT'):
        port = dict(re.findall(r'^#define (\w+) (dk64_\w+)$', open(os.path.join(ROOT, 'include/port_libc.h')).read(), re.M))
        ren = [' '.join([r.split()[0], port.get(r.split()[1], r.split()[1])]) for r in ren]
        weak = [port.get(w, w) for w in weak]
    # Targets whose C symbols carry a leading underscore (sh-elf: the Dreamcast build) set IMPORT_SYM_PREFIX.
    pre = os.environ.get('IMPORT_SYM_PREFIX', '')
    if pre:
        ren = [' '.join(pre + n for n in r.split()) for r in ren]
        weak = [pre + w for w in weak]
    tmp = obj + '.ren'
    open(tmp, 'w').write('\n'.join(ren) + '\n')
    r = run([os.environ.get('IMPORT_OBJCOPY', CROSS + 'objcopy'), f'--redefine-syms={tmp}'] + [f'--weaken-symbol={w}' for w in weak] + [obj])
    os.remove(tmp)
    if r.returncode:
        die(r.stderr)


def cmd_ld(src_ld, out_ld, syms_ld, gcc=False):
    """Link the imported objects right after their host files (NON_MATCHING only).
    With gcc (no asm-processor): also the handwritten asm in hasm/ after its host
    file, and libgcc (64-bit arithmetic helpers) in the always-resident boot segment."""
    hosts = {}
    defs = {}
    overlays = []  # (obj, section, address expression)
    for p in sorted(glob.glob(os.path.join(ROOT, 'imported/*/*.syms'))):
        name = os.path.basename(p)[:-5]
        seg = os.path.basename(os.path.dirname(p))
        seen = set()
        for line in open(p):
            f = line.split()
            dup = not line.startswith(('#', '@')) and len(f) >= 2 and '+' not in f[1] and f[1] in seen
            if not line.startswith(('#', '@')) and len(f) >= 2:
                seen.add(f[1])
            if dup:
                defs[f'__imp_{f[0]}'] = f[1]
                continue
            if line.startswith('# host '):
                hosts.setdefault(line.split()[2], []).append(f'build/us/imported/{seg}/{name}.o')
            elif line.startswith('@section '):
                _, sec, where = line.split()
                overlays.append((f'build/us/imported/{seg}/{name}.o', sec, where))
            elif not line.startswith('#') and '+' in line:
                their, our = line.split()[:2]
                defs[f'__imp_{their}'] = our
    allimp = [o for objs in hosts.values() for o in objs]
    if gcc:
        for c in glob.glob(os.path.join(ROOT, 'src/**/*.c'), recursive=True):
            for h in re.findall(r'(?<!#ifndef __GNUC__\n)^#pragma GLOBAL_ASM\("(hasm/[^"]+)\.s"\)', open(c, errors='replace').read(), re.M):
                hosts.setdefault(os.path.relpath(c, ROOT), []).append(f'build/us/{h}.s.o')
    text = open(src_ld).read()
    if gcc:
        seg = os.environ.get('LIBGCC_SEG', 'dk64_boot')  # gccbisect: global_asm
        if text.count(f'{seg}_TEXT_END = .;') != 1:
            die(f'{src_ld}: expected one {seg}_TEXT_END')
        text = text.replace(f'{seg}_TEXT_END = .;',
                            f'*libgcc.a:*(.text .text.*);\n        {seg}_TEXT_END = .;', 1)
        if text.count(f'{seg}_DATA_END = .;') != 1:
            die(f'{src_ld}: expected one {seg}_DATA_END')
        text = text.replace(f'{seg}_DATA_END = .;',
                            f'*libgcc.a:*(.rodata .rodata.* .data .data.*);\n        {seg}_DATA_END = .;', 1)
    if gcc:
        # gcc -fcommon (IDO's tentative definitions): commons without a real
        # definition elsewhere are allocated right after their object's .bss.
        text = re.sub(r'(build/us/\S+\.o)\(\.bss\);', r'\1(.bss);\n        \1(COMMON);\n        \1(.scommon);', text)
    # .data/.bss of an imported object only hold the weak copies of data its
    # function uses (our own definitions win), so keep them out of game RAM.
    allobjs = allimp
    laid = {(o, sec) for o, sec, w in overlays}
    unused = ('    .imported_unused 0x90000000 (NOLOAD) :\n    {\n' +
              ''.join(f'        {o}(.data);\n' * ((o, '.data') not in laid) +
                      f'        {o}(.bss);\n        {o}(COMMON);\n' * ((o, '.bss') not in laid)
                      for o in allobjs) + '    }\n\n')
    # Function-level statics: laid over the game's real data, so the function uses it.
    for o, sec, where in overlays:
        tag = re.sub(r'\W', '_', os.path.basename(o)[:-2] + sec)
        extra = f' {o}(COMMON);' if sec == '.bss' else ''
        unused += f'    .imp_{tag} ({where}) (NOLOAD) : SUBALIGN(4) {{ {o}({sec});{extra} }}\n'
    unused += '\n    /DISCARD/ :'
    if text.count('/DISCARD/ :') != 1:
        die(f'{src_ld}: expected one /DISCARD/ section')
    text = text.replace('/DISCARD/ :', unused.lstrip(), 1)
    for host, objs in hosts.items():
        for sec in ('.text', '.rodata'):
            pat = f'build/us/{host}.o({sec});'
            if pat not in text:
                # Host has no such section: after the segment's last object that has one.
                segdir = os.path.dirname(host).split('/')[1]
                cands = re.findall(rf'build/us/src/{segdir}/\S+\({re.escape(sec)}\);', text)
                if not cands:
                    die(f'{pat} not in {src_ld}, and no {sec} in {segdir}')
                pat = cands[-1]
            text = text.replace(pat, pat + ''.join(f'\n        {o}({sec});' for o in objs), 1)
    open(out_ld, 'w').write(text)
    # Jump tables of an imported function that splat left in shared rodata still
    # name labels in its asm, which is no longer linked: those tables are dead, so
    # give the labels a value. PROVIDE leaves them alone when NM_OFF brings the asm back.
    labels = set()
    for p in glob.glob(os.path.join(ROOT, 'imported/*/*.syms')):
        name = os.path.basename(p)[:-5]
        for asm in glob.glob(os.path.join(ROOT, f'asm/nonmatchings/**/{name}.s'), recursive=True):
            labels.update(re.findall(r'^\s*(?:jlabel\s+)?(\.L\w+)\s*:?\s*$', open(asm, errors='replace').read(), re.M))
    open(syms_ld, 'w').write(''.join(f'{k} = {v};\n' for k, v in sorted(defs.items())) +
                             ''.join(f'PROVIDE("{l}" = 0);\n' for l in sorted(labels)))


def main():
    a = sys.argv[1:]
    if not a:
        print(__doc__); return
    if a[0] == 'add':
        cmd_add(a[1:])
    elif a[0] == 'verify':
        cmd_add(a[1:], write=False)
    elif a[0] == 'obj':
        cmd_obj(a[1], a[2])
    elif a[0] == 'ld':
        cmd_ld(a[1], a[2], a[3], gcc='--gcc' in a[4:])
    else:
        print(__doc__)


if __name__ == '__main__':
    main()
