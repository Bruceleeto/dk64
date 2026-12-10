#!/usr/bin/env python3
"""Turn splat's MIPS data asm (asm/data/**/*.s) into x86 gas for the PC build.

Layout and labels are kept exactly; each value is emitted at its directive's
width in native (little-endian) order, so u32/u16/float reads see the right
value. Where the C declares a label as an array of bytes or halfwords
(c_widths()), its .words are split big-endian into those first. Sub-word
fields inside structs stay wrong until fixed per struct.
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


WIDTH_TYPES = {1: r"u8|s8|char|unsigned char|signed char|uchar", 2: r"u16|s16|short|unsigned short|ush"}


def c_widths():
    """Labels whose C declaration is a byte or halfword array/scalar."""
    widths = {}
    for base in ("include", "src", "imported"):
        for dirpath, _, files in os.walk(os.path.join(ROOT, base)):
            for fn in files:
                if not fn.endswith((".h", ".c")):
                    continue
                text = open(os.path.join(dirpath, fn), errors="replace").read()
                for w, types in WIDTH_TYPES.items():
                    pat = r"^\s*(?:extern\s+)?(?:const\s+)?(?:volatile\s+)?(?:%s)\s+(\w+)\s*(?:\[[^\]]*\]\s*)*;" % types
                    for m in re.finditer(pat, text, re.M):
                        widths.setdefault(m.group(1), w)
    return widths


def split_word(arg, width):
    """A .word list as big-endian bytes (.byte) or halves (.short)."""
    vals = []
    for a in arg.split(","):
        v = int(a.strip(), 0) & 0xFFFFFFFF
        if width == 1:
            vals += [(v >> 24) & 0xFF, (v >> 16) & 0xFF, (v >> 8) & 0xFF, v & 0xFF]
        else:
            vals += [(v >> 16) & 0xFFFF, v & 0xFFFF]
    return "%s %s" % (".byte" if width == 1 else ".short", ", ".join("0x%X" % x for x in vals))


def convert(src, dst, widths, addrs):
    """addrs collects each label's N64 address, from splat's comments; the
    returned value is where the file's last .space ends."""
    end = 0
    out = []
    width = 4
    pending = None
    for line in open(src):
        c = re.search(r"/\*\s*(?:[0-9A-F]+\s+)?(80[0-9A-F]{6})\b", line)
        if c and pending is not None:
            addrs[pending] = int(c.group(1), 16)
            pending = None
        sp = re.search(r"\.space\s+(0x[0-9A-Fa-f]+|\d+)", line)
        if c and sp:
            end = max(end, int(c.group(1), 16) + int(sp.group(1), 0))
        line = re.sub(r"/\*.*?\*/", "", line).strip()
        if not line or line.startswith((".include", ".set ")):
            continue
        m = re.match(r"(dlabel|glabel|jlabel)\s+(\S+)", line)
        if m:
            out.append(".globl %s\n.type %s, @object\n%s:" % (m.group(2), m.group(2), m.group(2)))
            width = widths.get(m.group(2), 4)
            pending = m.group(2)
            continue
        if line.startswith(".section"):
            sec = line.split()[1].rstrip(",")
            out.append(".section %s" % sec + (', "aw", @nobits' if sec == ".bss" else ""))
            out.append(".p2align 4")  # segments are 16-aligned on the N64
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
        if d == ".word" and width < 4 and re.fullmatch(r"[\s,0-9A-Fa-fx-]+", arg):
            out.append(split_word(arg, width))
            continue
        if d == ".short" and width == 1 and re.fullmatch(r"[\s,0-9A-Fa-fx-]+", arg):
            vals = [int(a.strip(), 0) & 0xFFFF for a in arg.split(",")]
            out.append(".byte " + ", ".join("0x%X, 0x%X" % (v >> 8, v & 0xFF) for v in vals))
            continue
        if d == ".word":
            arg = ", ".join("0" if a.strip().startswith(".L") else a.strip() for a in arg.split(","))
        out.append("%s %s" % (DIRECTIVES[d], arg))
    os.makedirs(os.path.dirname(dst), exist_ok=True)
    open(dst, "w").write("\n".join(out) + "\n")
    return end


SEGMENTS = ("dk64_boot", "global_asm", "multiplayer", "minecart", "bonus", "race", "critter", "boss",
            "jetpac", "menu", "arcade")
RAM_TOP = 0x80800000


def resolve_ram(name, v, seg_addrs):
    """A pin to a RAM address as label + offset in its own segment's data. The
    overlays share addresses, so the segment comes from the name, or from the
    address for global_asm and dk64_boot."""
    m = re.match(r"(?:D|func)_(%s)_" % "|".join(SEGMENTS), name)
    seg = m.group(1) if m else ("global_asm" if v >= 0x805FB300 else "dk64_boot" if v < 0x80024000 else None)
    if seg is None or seg not in seg_addrs:
        return None
    best = None
    for label, a in seg_addrs[seg].items():
        if a <= v and (best is None or a > best[1]):
            best = (label, a)
    if best is None:
        return None
    return best[0] if v == best[1] else "%s + 0x%X" % (best[0], v - best[1])


def pins(dst, defined, seg_addrs, top_name, top_start):
    vals = {}
    for name in ["undefined_syms.txt", "undefined_syms_auto.us.txt", "undefined_funcs_auto.us.txt",
                 "undefined_syms_ptr.txt", "undefined_syms_rel.txt"]:
        text = re.sub(r"/\*.*?\*/", "", open(os.path.join(ROOT, name)).read(), flags=re.S)
        for m in re.finditer(r"^\s*(\w+)\s*=\s*([^;]+);", text, re.M):
            vals[m.group(1)] = m.group(2).strip()
    for k in defined:
        vals.pop(k, None)
    for k, v in list(vals.items()):
        if re.fullmatch(r"0x80[0-7][0-9A-Fa-f]{5}", v) and int(v, 16) >= 0x80000400 and not k.startswith("func_"):
            a = int(v, 16)
            if a >= top_start:
                vals[k] = "%s + 0x%X" % (top_name, a - top_start)
            else:
                r = resolve_ram(k, a, seg_addrs)
                if r is not None:
                    vals[k] = r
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
    widths = c_widths()
    seg_addrs = {}
    top_start = 0
    srcs = []
    for dirpath, _, files in os.walk(os.path.join(ROOT, "asm", "data")):
        for fn in sorted(files):
            if fn.endswith(".s"):
                srcs.append(os.path.join(dirpath, fn))
    for src in sorted(srcs):
        rel = os.path.relpath(src, os.path.join(ROOT, "asm", "data"))
        seg = rel.split(os.sep)[0]
        end = convert(src, os.path.join(out_dir, rel), widths, seg_addrs.setdefault(seg, {}))
        if seg == "global_asm":
            top_start = max(top_start, end)
        defined |= set(re.findall(r"^\s*[dgj]label\s+(\S+)", open(src).read(), re.M))
    # Past global_asm's BSS, up to the 8 MB ceiling: buffers the game uses by address.
    with open(os.path.join(out_dir, "ram_top.s"), "w") as f:
        f.write(".section .bss, \"aw\", @nobits\n.p2align 4\n.globl pc_ram_top\npc_ram_top:\n.space 0x%X\n"
                % (RAM_TOP - top_start))
    pins(os.path.join(out_dir, "pins.ld"), defined, seg_addrs, "pc_ram_top", top_start)


if __name__ == "__main__":
    main()
