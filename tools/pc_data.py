#!/usr/bin/env python3
"""Turn splat's MIPS data asm (asm/data/**/*.s) into x86 gas for the PC build.

Layout and labels are kept exactly; each value is emitted at its directive's
width in native (little-endian) order, so u32/u16/float reads see the right
value. Sub-word fields packed into a .word stay wrong until fixed per asset.
Jump tables into asm labels (.L*) are dead in the all-C build and become 0.

Also writes pins.ld, a linker script of PROVIDE()s: the symbol pins
(undefined_syms*.txt, the relative ones in undefined_syms_rel.txt winning) and
the __imp_ aliases of imported functions (tools/import_fn.py cmd_obj). They
can't be .set in an object: ELF can't define a symbol relative to one that is
undefined in the same file.

Output goes under build/ only (it is derived from the ROM).
"""
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
DIRECTIVES = {".word": ".long", ".short": ".short", ".half": ".short", ".byte": ".byte",
              ".float": ".float", ".double": ".double", ".space": ".space", ".asciz": ".asciz",
              ".ascii": ".ascii"}


def convert(src, dst):
    out = []
    for line in open(src):
        line = re.sub(r"/\*.*?\*/", "", line).strip()
        if not line or line.startswith((".include", ".set ")):
            continue
        m = re.match(r"(dlabel|glabel|jlabel)\s+(\S+)", line)
        if m:
            out.append(".globl %s\n.type %s, @object\n%s:" % (m.group(2), m.group(2), m.group(2)))
            continue
        if line.startswith(".section"):
            sec = line.split()[1].rstrip(",")
            out.append(".section %s" % sec + (', "aw", @nobits' if sec == ".bss" else ""))
            continue
        if line.startswith(".align"):
            out.append(".p2align %s" % line.split()[1])
            continue
        if line.startswith(".size"):
            out.append(line)
            continue
        m = re.match(r"(\.\w+)\s*(.*)", line)
        if not m or m.group(1) not in DIRECTIVES:
            sys.exit("%s: unhandled: %s" % (src, line))
        d, arg = m.groups()
        if d == ".word":
            arg = ", ".join("0" if a.strip().startswith(".L") else a.strip() for a in arg.split(","))
        out.append("%s %s" % (DIRECTIVES[d], arg))
    os.makedirs(os.path.dirname(dst), exist_ok=True)
    open(dst, "w").write("\n".join(out) + "\n")


def pins(dst, defined):
    vals = {}
    for name in ["undefined_syms.txt", "undefined_syms_auto.us.txt", "undefined_funcs_auto.us.txt",
                 "undefined_syms_ptr.txt", "undefined_syms_rel.txt"]:
        text = re.sub(r"/\*.*?\*/", "", open(os.path.join(ROOT, name)).read(), flags=re.S)
        for m in re.finditer(r"^\s*(\w+)\s*=\s*([^;]+);", text, re.M):
            vals[m.group(1)] = m.group(2).strip()
    for k in defined:
        vals.pop(k, None)
    # Same rule as import_fn.py cmd_obj: offsets and second names go via __imp_.
    for dirpath, _, files in os.walk(os.path.join(ROOT, "imported")):
        for fn in sorted(files):
            if not fn.endswith(".syms"):
                continue
            seen = set()
            for line in open(os.path.join(dirpath, fn)):
                f = line.split()
                if line.startswith(("#", "@")) or len(f) < 2:
                    continue
                their, our = f[0], f[1]
                if "+" in our or our in seen:
                    vals["__imp_" + their] = our
                seen.add(our)
    with open(dst, "w") as f:
        for k, v in vals.items():
            f.write("PROVIDE(%s = %s);\n" % (k, v))


def main():
    out_dir = sys.argv[1]
    defined = set()
    srcs = []
    for dirpath, _, files in os.walk(os.path.join(ROOT, "asm", "data")):
        for fn in sorted(files):
            if fn.endswith(".s"):
                srcs.append(os.path.join(dirpath, fn))
    for src in sorted(srcs):
        rel = os.path.relpath(src, os.path.join(ROOT, "asm", "data"))
        convert(src, os.path.join(out_dir, rel))
        defined |= set(re.findall(r"^\s*[dgj]label\s+(\S+)", open(src).read(), re.M))
    pins(os.path.join(out_dir, "pins.ld"), defined)


if __name__ == "__main__":
    main()
