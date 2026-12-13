#!/usr/bin/env python3
"""NON_MATCHING link script for the N64 build (the Makefile runs it).

  python3 tools/nm_link.py IN.ld OUT.ld SYMS.ld [--gcc]

- imported/<seg>/<name>.c (C for one function, built with imported/include) is linked right
  after the file that holds that function's GLOBAL_ASM (its host). Its .data/.bss are only
  the initialisers and statics of that function; a file that has them says where the game
  keeps them with a line `// N64 NON_MATCHING link (tools/nm_link.py): .data at SYM+0xN`,
  and they are laid there (NOLOAD: the bytes are the game's own).
- With gcc (no asm-processor): the handwritten asm in hasm/ after its host file, and libgcc
  (64-bit arithmetic helpers) in the always-resident boot segment.
- SYMS.ld gives a value to the jump-table labels of imported functions' asm, which is no
  longer linked (PROVIDE: NM_OFF brings the asm back).
"""
import glob
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PLACE = re.compile(r'^// N64 NON_MATCHING link \(tools/nm_link\.py\): (\.\w+) at (\S+)$', re.M)


def die(msg):
    sys.exit(f'nm_link.py: {msg}')


def main(src_ld, out_ld, syms_ld, gcc=False):
    asm_host = {}  # function name -> host .c, from the GLOBAL_ASM pragmas
    srcs = glob.glob(os.path.join(ROOT, 'src/**/*.c'), recursive=True)
    texts = {c: open(c, errors='replace').read() for c in srcs}
    for c, t in texts.items():
        for name in re.findall(r'^#pragma GLOBAL_ASM\("asm/nonmatchings/\S+/(\w+)\.s"\)', t, re.M):
            asm_host[name] = os.path.relpath(c, ROOT)
    hosts = {}
    overlays = []  # (obj, section, address expression)
    imported = sorted(glob.glob(os.path.join(ROOT, 'imported/*/*.c')))
    for p in imported:
        name = os.path.basename(p)[:-2]
        seg = os.path.basename(os.path.dirname(p))
        obj = f'build/us/imported/{seg}/{name}.o'
        if name not in asm_host:
            die(f'no GLOBAL_ASM for {name} (imported/{seg}/{name}.c) in src')
        hosts.setdefault(asm_host[name], []).append(obj)
        for sec, where in PLACE.findall(open(p).read()):
            overlays.append((obj, sec, where))
    allimp = [o for objs in hosts.values() for o in objs]
    if gcc:
        for c, t in texts.items():
            for h in re.findall(r'(?<!#ifndef __GNUC__\n)^#pragma GLOBAL_ASM\("(hasm/[^"]+)\.s"\)', t, re.M):
                hosts.setdefault(os.path.relpath(c, ROOT), []).append(f'build/us/{h}.s.o')
    text = open(src_ld).read()
    if gcc:
        seg = os.environ.get('LIBGCC_SEG', 'dk64_boot')  # gccbisect: global_asm
        for kind, secs in (('TEXT', '.text .text.*'), ('DATA', '.rodata .rodata.* .data .data.*')):
            mark = f'{seg}_{kind}_END = .;'
            if text.count(mark) != 1:
                die(f'{src_ld}: expected one {mark}')
            text = text.replace(mark, f'*libgcc.a:*({secs});\n        {mark}', 1)
        # gcc -fcommon (IDO's tentative definitions): commons without a real
        # definition elsewhere are allocated right after their object's .bss.
        text = re.sub(r'(build/us/\S+\.o)\(\.bss\);', r'\1(.bss);\n        \1(COMMON);\n        \1(.scommon);', text)
    # Statics and initialisers go over the game's own data, where the game keeps them.
    # An imported object has no other data; any that turns up is kept out of game RAM.
    laid = {(o, sec) for o, sec, w in overlays}
    extra = ('    .imported_unused 0x90000000 (NOLOAD) :\n    {\n' +
             ''.join(f'        {o}(.data);\n' * ((o, '.data') not in laid) +
                     f'        {o}(.bss);\n        {o}(COMMON);\n' * ((o, '.bss') not in laid)
                     for o in allimp) + '    }\n\n')
    for o, sec, where in overlays:
        tag = re.sub(r'\W', '_', os.path.basename(o)[:-2] + sec)
        common = f' {o}(COMMON);' if sec == '.bss' else ''
        extra += f'    .imp_{tag} ({where}) (NOLOAD) : SUBALIGN(4) {{ {o}({sec});{common} }}\n'
    extra += '\n    /DISCARD/ :'
    if text.count('/DISCARD/ :') != 1:
        die(f'{src_ld}: expected one /DISCARD/ section')
    text = text.replace('/DISCARD/ :', extra.lstrip(), 1)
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
    labels = set()
    for p in imported:
        name = os.path.basename(p)[:-2]
        for asm in glob.glob(os.path.join(ROOT, f'asm/nonmatchings/**/{name}.s'), recursive=True):
            labels.update(re.findall(r'^\s*(?:jlabel\s+)?(\.L\w+)\s*:?\s*$', open(asm, errors='replace').read(), re.M))
    open(syms_ld, 'w').write(''.join(f'PROVIDE("{l}" = 0);\n' for l in sorted(labels)))


if __name__ == '__main__':
    a = sys.argv[1:]
    if len(a) < 3:
        print(__doc__)
        sys.exit(1)
    main(a[0], a[1], a[2], gcc='--gcc' in a[3:])
