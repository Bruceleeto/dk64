#!/usr/bin/env python3
"""Compare a non-matching C function with its original asm, structurally.

Matching is gone, so this answers "does it do the same things?" instead:
  * calls, in order
  * globals referenced (with counts)
  * integer and float constants used
  * instruction count
Run after `make NON_MATCHING=1`. Differences are what to look at; register
allocation and scheduling are ignored.

Usage: tools/fncompare.py FUNC [FUNC...]
"""
import collections
import difflib
import glob
import os
import re
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OBJDUMP = 'mips-linux-gnu-objdump'
NM = 'mips-linux-gnu-nm'

INSN = re.compile(r'^\s*/\* [0-9A-F]+ [0-9A-F]+ [0-9A-F]{8} \*/\s+(\S+)\s*(.*)$')


def parse_orig(func):
    paths = glob.glob(os.path.join(ROOT, 'asm', 'nonmatchings', '**', func + '.s'), recursive=True)
    if not paths:
        sys.exit(f'{func}: no original asm found')
    text = open(paths[0]).read()
    calls, syms, ints, floats = [], collections.Counter(), collections.Counter(), collections.Counter()
    count = 0
    # late_rodata constants
    for kind, val in re.findall(r'\.(float|double|word)\s+([^\s]+)', text.split('.section .text')[0]):
        if kind == 'word':
            try:
                floats[round(struct.unpack('>f', struct.pack('>I', int(val, 0)))[0], 6)] += 1
            except ValueError:
                pass
        else:
            floats[round(float(val), 6)] += 1
    for line in text.splitlines():
        m = INSN.match(line)
        if not m:
            continue
        count += 1
        op, args = m.groups()
        if op in ('jal',):
            calls.append(args.strip())
        for s in re.findall(r'%hi\(([A-Za-z_]\w*)', args):
            syms[s] += 1
        if op == 'lui':
            hm = re.search(r'\((0x[0-9A-F]+) >> 16\)', args)
            if hm:
                v = int(hm.group(1), 16)
                if v & 0xFFFF == 0 and (v >> 16) & 0x7F80:  # float-looking upper half
                    floats[round(struct.unpack('>f', struct.pack('>I', v))[0], 6)] += 1
                else:
                    ints[v] += 1
        elif op == 'addiu' and args.startswith('$sp, $sp'):
            pass  # stack frame size
        elif op in ('addiu', 'ori', 'slti', 'sltiu', 'andi', 'xori') and '%' not in args:
            v = args.split(',')[-1].strip()
            if re.fullmatch(r'-?0x[0-9A-Fa-f]+|-?\d+', v):
                ints[int(v, 0)] += 1
    floats.pop(0.0, None)
    for local in re.findall(r'dlabel (\w+)', text):  # late_rodata: compared as float values
        syms.pop(local, None)
    ints.pop(0, None)
    return calls, syms, ints, floats, count


def find_object(func):
    for obj in glob.glob(os.path.join(ROOT, 'build', 'us', 'src', '**', '*.o'), recursive=True):
        out = subprocess.run([NM, '--defined-only', obj], capture_output=True, text=True).stdout
        if re.search(r' T ' + re.escape(func) + r'$', out, re.M):
            return obj
    sys.exit(f'{func}: not found in any built C object (is it built with NON_MATCHING=1?)')


def rodata_value(obj, sect, off, size):
    out = subprocess.run([OBJDUMP, '-s', '-j', sect, obj], capture_output=True, text=True).stdout
    data = bytearray()
    for line in out.splitlines():
        m = re.match(r'^\s*([0-9a-f]+) ((?:[0-9a-f]{2,8} ?){1,4})', line)
        if m:
            data += bytes.fromhex(m.group(2).replace(' ', ''))
    chunk = data[off:off + size]
    if len(chunk) < size:
        return None
    return struct.unpack('>d' if size == 8 else '>f', chunk)[0]


def parse_new(func):
    obj = find_object(func)
    out = subprocess.run([OBJDUMP, '-dr', '--no-show-raw-insn', '-M', 'no-aliases', obj],
                         capture_output=True, text=True).stdout
    body = out.split(f'<{func}>:')[1].split('\n\n')[0].splitlines()
    calls, syms, ints, floats = [], collections.Counter(), collections.Counter(), collections.Counter()
    count = 0
    last_insn = None    # (op, args) of the instruction a relocation applies to
    hi = {}             # section -> upper half from the last HI16 (REL addends live in the insn)
    lui_regs = {}       # reg -> lui value, to fold lui+ori/addiu into one constant
    for line in body:
        rm = re.match(r'^\s+[0-9a-f]+: (R_MIPS_\w+)\s+(\S+)', line)
        if rm:
            rtype, target = rm.groups()
            op, args = last_insn
            if rtype == 'R_MIPS_26':
                calls.append(target)
            elif target.startswith('.'):
                sect = target.split('+')[0]
                if rtype == 'R_MIPS_HI16':
                    hi[sect] = int(args.split(',')[-1], 0)
                    reg = args.split(',')[0]
                    lui_regs.pop(reg, None)
                elif rtype == 'R_MIPS_LO16' and sect in hi and op in ('lwc1', 'ldc1'):
                    lo = int(re.search(r',(-?(?:0x[0-9a-f]+|\d+))\(', args).group(1), 0)
                    v = rodata_value(obj, sect, (hi[sect] << 16) + lo, 8 if op == 'ldc1' else 4)
                    if v is not None:
                        floats[round(v, 6)] += 1
            elif rtype == 'R_MIPS_HI16':
                syms[target.split('+')[0]] += 1
                lui_regs.pop(args.split(',')[0], None)
            continue
        im = re.match(r'^\s+[0-9a-f]+:\s+(\S+)\s*(.*)$', line)
        if not im:
            continue
        count += 1
        op, args = im.groups()
        last_insn = (op, args)
        if op == 'lui':
            reg = args.split(',')[0]
            v = int(args.split(',')[-1], 0) << 16
            lui_regs[reg] = v
        elif op in ('ori', 'addiu') and args.split(',')[1] in lui_regs and \
                re.fullmatch(r'-?0x[0-9a-fA-F]+|-?\d+', args.split(',')[-1].strip()):
            base = lui_regs.pop(args.split(',')[1])
            v = int(args.split(',')[-1], 0)
            ints[(base | v) if op == 'ori' else (base + v) & 0xFFFFFFFF] += 1
            continue
        elif op == 'addiu' and args.startswith('sp,sp'):
            pass  # stack frame size
        elif op in ('addiu', 'ori', 'slti', 'sltiu', 'andi', 'xori'):
            v = args.split(',')[-1].strip()
            if re.fullmatch(r'-?0x[0-9a-fA-F]+|-?\d+', v):
                ints[int(v, 0)] += 1
        elif op == 'mtc1' and args.split(',')[0] in lui_regs:
            v = lui_regs.pop(args.split(',')[0])
            floats[round(struct.unpack('>f', struct.pack('>I', v))[0], 6)] += 1
    for v in lui_regs.values():  # luis used as plain values
        if v & 0x7F800000 and not (v & 0xFFFF):
            floats[round(struct.unpack('>f', struct.pack('>I', v))[0], 6)] += 1
        else:
            ints[v] += 1
    ints.pop(0, None)
    floats.pop(0.0, None)
    return calls, syms, ints, floats, count


def show_counter_diff(label, a, b, fmt=str):
    """Compare which values are used; how often depends on register allocation."""
    only_a = set(a) - set(b)
    only_b = set(b) - set(a)
    if not only_a and not only_b:
        print(f'  {label}: same')
        return
    print(f'  {label}:')
    for k in sorted(only_a, key=str):
        print(f'    - original only: {fmt(k)}')
    for k in sorted(only_b, key=str):
        print(f'    + new only:      {fmt(k)}')


def main():
    for func in sys.argv[1:]:
        oc, os_, oi, of, on = parse_orig(func)
        nc, ns, ni, nf, nn = parse_new(func)
        print(f'{func}: {on} -> {nn} instructions')
        # sqrtf as a call or an instruction is the same thing
        oc = [c for c in oc if c != 'sqrtf']
        nc = [c for c in nc if c != 'sqrtf']
        if oc == nc:
            print(f'  calls: same ({len(oc)})')
        else:
            print('  calls:')
            for l in difflib.unified_diff(oc, nc, 'original', 'new', lineterm='', n=1):
                if not l.startswith(('---', '+++')):
                    print('    ' + l)
        show_counter_diff('globals', os_, ns)
        show_counter_diff('int constants', oi, ni, lambda v: hex(v) if abs(v) > 9 else str(v))
        show_counter_diff('float constants', of, nf)


if __name__ == '__main__':
    main()
