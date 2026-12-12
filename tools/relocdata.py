#!/usr/bin/env python3
"""Make global_asm pointers in splat's data output relocatable.

splat emits many pointers in global_asm data as plain numbers, often split
into .byte/.short pieces (`.short 0x806D` `.short 0x21E4`). In a NON_MATCHING
build code and data move, and those numbers then point at the wrong place.

    python3 tools/relocdata.py --scan MATCHING_ELF
        Finds every 4-byte-aligned spot in asm/data/global_asm whose value is
        exactly the address of a symbol in global_asm, and writes the list to
        tools/relocdata_ptrs.txt (committed; regenerate after a re-split
        changes the data files).
    python3 tools/relocdata.py
        Applies the list (run by the Makefile after `splat split`): each spot
        becomes `.word ptr_XXXXXXXX`, and undefined_syms_ptr.txt pins
        `ptr_XXXXXXXX = 0xXXXXXXXX;`. tools/relsyms.py then redefines those as
        `nearest symbol + offset`. The matching build's bytes don't change.
        Safe to run twice.
"""
import glob
import os
import re
import subprocess
import sys

LO, HI = 0x805FB300, 0x807FF100  # global_asm
FILES = 'asm/data/global_asm/*.s'
LIST = 'tools/relocdata_ptrs.txt'
LINE = re.compile(r'^\s*/\* [0-9A-F]+ ([0-9A-F]{8}) [0-9A-F]* ?\*/ \.(byte|short|word)\s+(0x[0-9A-Fa-f]+|\d+|ptr_[0-9A-F]{8})\s*$')
SIZE = {'byte': 1, 'short': 2, 'word': 4}

# Pointers from global_asm data into an overlay. Overlays share one VRAM, so an
# address alone doesn't say which function is meant and --scan can't find these.
# Player control states 0x85/0x86 (D_global_asm_80750B50) run menu code.
OVERLAY_PTRS = {
    ('data_14DA40.data.s', 0x8074C128): 'func_bonus_800277F8',  # actor behaviour table D_global_asm_8074C0A0
    ('data_14DA40.data.s', 0x8074C158): 'func_bonus_80027F14',  # actor behaviour table D_global_asm_8074C0A0
    ('data_14DA40.data.s', 0x8074C198): 'func_minecart_80024B00',  # actor behaviour table D_global_asm_8074C0A0
    ('data_14DA40.data.s', 0x8074C1FC): 'func_minecart_80024FD0',  # actor behaviour table D_global_asm_8074C0A0
    ('data_14DA40.data.s', 0x8074C290): 'func_bonus_8002A398',  # actor behaviour table D_global_asm_8074C0A0
    ('data_14DA40.data.s', 0x8074C32C): 'func_critter_80027DC0',  # actor behaviour table D_global_asm_8074C0A0
    ('data_14DA40.data.s', 0x8074C340): 'func_critter_80028120',  # actor behaviour table D_global_asm_8074C0A0
    ('data_14DA40.data.s', 0x8074C384): 'func_boss_800254D0',  # actor behaviour table D_global_asm_8074C0A0
    ('data_14DA40.data.s', 0x8074C3A0): 'func_race_80024690',  # actor behaviour table D_global_asm_8074C0A0
    ('data_14DA40.data.s', 0x8074C3FC): 'func_minecart_800286EC',  # actor behaviour table D_global_asm_8074C0A0
    ('data_14DA40.data.s', 0x8074C408): 'func_bonus_8002570C',  # actor behaviour table D_global_asm_8074C0A0
    ('data_14DA40.data.s', 0x8074C414): 'func_boss_8002DCE0',  # actor behaviour table D_global_asm_8074C0A0
    ('data_14DA40.data.s', 0x8074C434): 'func_boss_80030888',  # actor behaviour table D_global_asm_8074C0A0
    ('data_14DA40.data.s', 0x8074C48C): 'func_boss_8002C964',  # actor behaviour table D_global_asm_8074C0A0
    ('data_14DA40.data.s', 0x8074C4A0): 'func_bonus_80024158',  # actor behaviour table D_global_asm_8074C0A0
    ('data_14DA40.data.s', 0x8074C504): 'func_boss_8002D230',  # actor behaviour table D_global_asm_8074C0A0
    ('data_14DA40.data.s', 0x8074C510): 'func_minecart_80026DA8',  # actor behaviour table D_global_asm_8074C0A0
    ('data_14DA40.data.s', 0x8074C51C): 'func_minecart_80027778',  # actor behaviour table D_global_asm_8074C0A0
    ('data_14DA40.data.s', 0x8074C530): 'func_boss_8002DE04',  # actor behaviour table D_global_asm_8074C0A0
    ('data_14DA40.data.s', 0x8074C534): 'func_boss_8002EA7C',  # actor behaviour table D_global_asm_8074C0A0
    ('data_14DA40.data.s', 0x8074C550): 'func_bonus_8002881C',  # actor behaviour table D_global_asm_8074C0A0
    ('data_14DA40.data.s', 0x8074C558): 'func_race_80026F04',  # actor behaviour table D_global_asm_8074C0A0
    ('data_14DA40.data.s', 0x8074C564): 'func_race_800274C0',  # actor behaviour table D_global_asm_8074C0A0
    ('data_14DA40.data.s', 0x8074C570): 'func_race_8002A0AC',  # actor behaviour table D_global_asm_8074C0A0
    ('data_14DA40.data.s', 0x8074C57C): 'func_race_8002DC24',  # actor behaviour table D_global_asm_8074C0A0
    ('data_14DA40.data.s', 0x8074C58C): 'func_race_8002E484',  # actor behaviour table D_global_asm_8074C0A0
    ('data_14DA40.data.s', 0x8074C5AC): 'func_race_8002B964',  # actor behaviour table D_global_asm_8074C0A0
    ('data_14DA40.data.s', 0x8074C5C0): 'func_bonus_8002AAA4',  # actor behaviour table D_global_asm_8074C0A0
    ('data_14DA40.data.s', 0x8074C5C4): 'func_bonus_8002AD10',  # actor behaviour table D_global_asm_8074C0A0
    ('data_14DA40.data.s', 0x8074C5E0): 'func_critter_80029118',  # actor behaviour table D_global_asm_8074C0A0
    ('data_155850.data.s', 0x80750F78): 'func_menu_80031B08',
    ('data_155850.data.s', 0x80750F80): 'func_menu_80031A5C',
}


def parse(path):
    """-> list of lines, and {vram: (line index, size, value)} for data lines."""
    lines = open(path).read().split('\n')
    items = {}
    for i, line in enumerate(lines):
        m = LINE.match(line)
        if m:
            v = m.group(3)
            value = int(v[4:], 16) if v.startswith('ptr_') else int(v, 0)
            items[int(m.group(1), 16)] = (i, SIZE[m.group(2)], value)
    return lines, items


def word_at(items, vram):
    """Value of the 4 bytes at vram if data lines cover exactly them, else None."""
    value, addr, idx = 0, vram, []
    while addr < vram + 4:
        if addr not in items:
            return None
        i, size, v = items[addr]
        if addr + size > vram + 4:
            return None
        value = (value << (8 * size)) | (v & ((1 << (8 * size)) - 1))
        idx.append(i)
        addr += size
    return value, idx


def scan(elf):
    out = subprocess.run(['mips-linux-gnu-nm', elf], capture_output=True, text=True, check=True).stdout
    targets = {int(p[0], 16) for p in (l.split() for l in out.splitlines()) if len(p) == 3 and LO <= int(p[0], 16) < HI}
    sites = []
    for path in sorted(glob.glob(FILES)):
        lines, items = parse(path)
        for vram in sorted(items):
            if vram % 4:
                continue
            w = word_at(items, vram)
            if w and w[0] in targets:
                sites.append(f'{os.path.basename(path)} {vram:08X}')
    with open(LIST, 'w') as f:
        f.write('# Generated by tools/relocdata.py --scan: global_asm pointers in splat data output.\n')
        f.write('\n'.join(sites) + '\n')
    print(f'relocdata: {len(sites)} pointer sites')


def apply():
    sites = {}
    for line in open(LIST):
        if line.strip() and not line.startswith('#'):
            name, vram = line.split()
            sites.setdefault(name, []).append(int(vram, 16))
    pinned = set()
    for path in sorted(glob.glob(FILES)):
        base = os.path.basename(path)
        vrams = sites.get(base, [])
        named = {v: n for (f, v), n in OVERLAY_PTRS.items() if f == base}
        if not vrams and not named:
            continue
        lines, items = parse(path)
        changed = False
        for vram, name in named.items():
            if any(l is not None and f' {vram:08X} ' in l and l.endswith(f'.word {name}') for l in lines):
                continue  # already applied
            w = word_at(items, vram)
            if w is None:
                sys.exit(f'relocdata: {path} {vram:08X} is not a 4-byte data spot')
            lines[w[1][0]] = re.match(r'^\s*/\*.*?\*/', lines[w[1][0]]).group(0) + f' .word {name}'
            for j in w[1][1:]:
                lines[j] = None
            changed = True
        for vram in vrams:
            if any(l is not None and f' {vram:08X} ' in l and re.search(r'\.word\s+[A-Za-z_]\w*\s*$', l) for l in lines):
                continue  # splat already wrote it as a symbol (a named function): relocatable as it is
            w = word_at(items, vram)
            if w is None:
                sys.exit(f'relocdata: {path} {vram:08X} is not a 4-byte data spot; rerun --scan')
            value, idx = w
            pinned.add(value)
            new = re.match(r'^\s*/\*.*?\*/', lines[idx[0]]).group(0) + f' .word ptr_{value:08X}'
            if lines[idx[0]] != new or len(idx) > 1:
                lines[idx[0]] = new
                for i in idx[1:]:
                    lines[i] = None
                changed = True
        if changed:
            open(path, 'w').write('\n'.join(l for l in lines if l is not None))
    with open('undefined_syms_ptr.txt', 'w') as f:
        f.write('/* Generated by tools/relocdata.py. Overridden by undefined_syms_rel.txt. */\n')
        for v in sorted(pinned):
            f.write(f'ptr_{v:08X} = 0x{v:08X};\n')
    print(f'relocdata: {len(pinned)} global_asm pointer targets')
    unpin_labels()


def unpin_labels():
    """Drop splat's numeric pins for names an asm object already defines.

    undefined_syms_auto/undefined_funcs_auto pin many names that are also
    dlabel/glabel'd in asm/data (or hasm). The script value wins over the
    label, so the name would stay put when its object moves. Without the pin
    the label defines it, at the same address in a matching build.
    """
    # label -> the VRAM splat wrote on the first data/instruction line after it.
    # Labels the assembler would place elsewhere (an odd address before an
    # aligned directive) keep their pin.
    labels = {}
    label_re = re.compile(r'^\s*(?:dlabel|glabel|jlabel)\s+(\w+)')
    vram_re = re.compile(r'^\s*/\* (?:[0-9A-F]+ )?([0-9A-F]{8})\b')
    for path in glob.glob('asm/**/*.s', recursive=True) + glob.glob('src/**/*.s', recursive=True):
        if '/nonmatchings/' in path:
            continue
        pending = []
        for line in open(path):
            m = label_re.match(line)
            if m:
                pending.append(m.group(1))
                continue
            m = vram_re.match(line)
            if m and pending:
                for name in pending:
                    labels[name] = int(m.group(1), 16)
                pending = []
    dropped = 0
    for name in ('undefined_syms_auto.us.txt', 'undefined_funcs_auto.us.txt'):
        out = []
        for line in open(name):
            m = re.match(r'\s*(\w+)\s*=\s*(0x[0-9A-Fa-f]+)', line)
            if m and labels.get(m.group(1)) == int(m.group(2), 16):
                dropped += 1
                continue
            out.append(line)
        open(name, 'w').write(''.join(out))
    print(f'relocdata: unpinned {dropped} names defined by asm labels')
    relocate_literal_hilo(labels)
    defuse_tamper_checks()


# Code-checksum constants of the game's anti-tamper checks, and the asm that tests them.
TAMPER_SUMS = {0x624C9A6C, 0x3D6E227F}


def defuse_tamper_checks():
    """`beq $v1, $at, L` right after loading a checksum constant into $at becomes the
    prelude's beq_tamper macro, which always branches in NON_MATCHING builds."""
    fixed = 0
    for path in glob.glob('asm/nonmatchings/**/*.s', recursive=True):
        text = open(path).read()
        if not any(f'0x{k:08X} & 0xFFFF' in text for k in TAMPER_SUMS):
            continue
        lines = text.split('\n')
        for i, line in enumerate(lines):
            if not any(f'ori        $at, $at, (0x{k:08X} & 0xFFFF)' in line for k in TAMPER_SUMS):
                continue
            j = i + 1
            if 'beq_tamper' in lines[j]:
                continue  # already defused
            m = re.search(r'\bbeq(\s+)(\$\w+, \$at, )', lines[j])
            assert m, f'{path}: no beq after checksum constant'
            lines[j] = lines[j].replace(m.group(0), f'beq_tamper {m.group(2)}', 1)
            fixed += 1
        open(path, 'w').write('\n'.join(lines))
    print(f'relocdata: defused {fixed} anti-tamper checks')


def relocate_literal_hilo(labels):
    """Turn `lui $r, (0x80750000 >> 16)` ... `op $x, 0x5CC($r)` in splat asm into
    %hi/%lo of the label at that address, when one exists in global_asm."""
    by_addr = {}
    for name, addr in labels.items():
        if LO <= addr < HI:
            by_addr.setdefault(addr, name)
    lui_re = re.compile(r'lui\s+\$(\w+),\s*\((0x[0-9A-Fa-f]{8}) >> 16\)')
    use_re = re.compile(r'(\w+\s+\$\w+,\s*)(-?0x[0-9A-Fa-f]+|-?\d+)\(\$(\w+)\)')
    fixed = 0
    for path in glob.glob('asm/nonmatchings/global_asm/**/*.s', recursive=True):
        lines = open(path).read().split('\n')
        changed = False
        for i, line in enumerate(lines):
            m = lui_re.search(line)
            if not m:
                continue
            reg, hi = m.group(1), int(m.group(2), 16)
            for j in range(i + 1, min(i + 16, len(lines))):
                u = use_re.search(lines[j])
                if u and u.group(3) == reg:
                    lo = int(u.group(2), 0)
                    lo = lo - 0x10000 if lo >= 0x8000 else lo
                    name = by_addr.get((hi + lo) & 0xFFFFFFFF)
                    if name:
                        lines[i] = line.replace(m.group(0), f'lui        ${reg}, %hi({name})')
                        lines[j] = lines[j].replace(u.group(0), f'{u.group(1)}%lo({name})(${reg})')
                        changed = True
                        fixed += 1
                    break
        if changed:
            open(path, 'w').write('\n'.join(lines))
    print(f'relocdata: relocated {fixed} literal hi/lo pairs')


if __name__ == '__main__':
    if len(sys.argv) == 3 and sys.argv[1] == '--scan':
        scan(sys.argv[2])
    else:
        apply()
